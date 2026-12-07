%{
/* sql.y  --  MiniSQL: gramatica + generacion de codigo + analizador lexico.
 *
 * Mismo esquema que hoc6.y:
 *   1) yyparse() reconoce UNA sentencia terminada en ';'
 *   2) mientras la reconoce, las acciones GENERAN CODIGO para la maquina
 *      de pila (arreglo prog[]), llamando a code()
 *   3) al llegar al ';' se devuelve 1 y run() EJECUTA ese codigo
 */
#include "sql.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <setjmp.h>
#include <unistd.h>

#define code2(c1,c2)        code(c1); code(c2)
#define code3(c1,c2,c3)     code(c1); code(c2); code(c3)
#define code4(c1,c2,c3,c4)  code(c1); code(c2); code(c3); code(c4)

int  yylex(void);
void yyerror(char *s);
void init(void);
void nueva_sentencia(void);
extern int lexerr, hubo_error;   /* banderas de error (se definen abajo) */
%}

%union {
    Symbol *sym;        /* apuntador a la tabla de simbolos        */
    Inst   *inst;       /* direccion de una instruccion de maquina */
    int     n;          /* contadores y tipos de columna           */
    struct Orden ord;   /* resultado de ORDER BY                   */
}

%token <sym> NUMBER STRING IDENT TABNAME
%token CREATE TABLE DROP INSERT INTO VALUES SELECT FROM WHERE
%token UPDATE SET DELETE SHOW TABLES DESCRIBE TRACE ON OFF
%token TK_INT TK_FLOAT TK_TEXT NULO IS
%token ORDER BY ASC DESC COUNT SAVE LOAD

%type <inst> expr where_opt selhead
%type <sym>  ident
%type <n>    tipo coldefs idlist exprlist asiglist selcols collist dir
%type <ord>  order_opt

/* precedencia: de menor a mayor */
%left   OR
%left   AND
%right  NOT
%nonassoc EQ NE LT LE GT GE IS
%left   '+' '-'
%left   '*' '/'
%left   UNARYMINUS
%%

/* ================= SENTENCIAS ================= */

list:     /* nada */
        | list ';'
        | list stmt ';'   { code(STOP); return 1; }
        | list error ';'  { yyerrok; initcode(); lexerr = 0; hubo_error = 0;
                            nueva_sentencia(); }
        ;

stmt:     create | drop | insert | select | update | delete
        | show | describe | trace | save | load
        ;

/* ---- CREATE TABLE t (col tipo, ...) ---- */
create:   CREATE TABLE ident '(' coldefs ')'
              { code3(createcode, (Inst)$3, ARGI($5)); }
        ;
coldefs:  coldef              { $$ = 1; }
        | coldefs ',' coldef  { $$ = $1 + 1; }
        ;
coldef:   ident tipo   /* mete en la pila: nombre y tipo de la columna */
              { code2(namepush, (Inst)$1); code2(typepush, ARGI($2)); }
        ;
tipo:     TK_INT   { $$ = C_INT; }
        | TK_FLOAT { $$ = C_FLOAT; }
        | TK_TEXT  { $$ = C_TEXT; }
        ;

/* ---- DROP TABLE t ---- */
drop:     DROP TABLE ident   { code2(dropcode, (Inst)$3); }
        ;

/* ---- INSERT INTO t [(cols)] VALUES (v1, v2, ...) ---- */
insert:   INSERT INTO ident VALUES '(' exprlist ')'
              { code4(insertcode, (Inst)$3, ARGI(0), ARGI($6)); }
        | INSERT INTO ident '(' idlist ')' VALUES '(' exprlist ')'
              { code4(insertcode, (Inst)$3, ARGI($5), ARGI($9)); }
        ;
idlist:   ident               { code2(namepush, (Inst)$1); $$ = 1; }
        | idlist ',' ident    { code2(namepush, (Inst)$3); $$ = $1 + 1; }
        ;
exprlist: expr                { $$ = 1; }
        | exprlist ',' expr   { $$ = $1 + 1; }
        ;

/* ---- SELECT * | c1, c2 | COUNT(*)  FROM t [WHERE cond] [ORDER BY c [ASC|DESC]] ----
 * Igual que "while" en hoc: se reserva una CABECERA con huecos y se
 * rellenan cuando ya se conoce el codigo de la condicion:
 *   h[0]=selectcode h[1]=cond h[2]=fin h[3]=tabla h[4]=ncols
 *   h[5]=columna del ORDER BY (o 0)  h[6]=1 si es DESC               */
select:   selhead where_opt order_opt
              { Inst *h = $1;
                h[1] = (Inst)$2;          /* codigo de la condicion   */
                h[2] = (Inst)progp;       /* siguiente sentencia      */
                h[5] = (Inst)$3.col;
                h[6] = ARGI($3.desc); }
        ;
selhead:  SELECT selcols FROM ident
              { $$ = code(selectcode);
                code4(STOP, STOP, (Inst)$4, ARGI($2));
                code2(STOP, ARGI(0)); }
        ;
selcols:  '*'                 { $$ = 0; }
        | COUNT '(' '*' ')'   { $$ = -1; }        /* -1 = contar filas */
        | collist
        ;
collist:  ident               { code2(namepush, (Inst)$1); $$ = 1; }
        | collist ',' ident   { code2(namepush, (Inst)$3); $$ = $1 + 1; }
        ;
order_opt: /* nada */         { $$.col = 0; $$.desc = 0; }
        | ORDER BY ident dir  { $$.col = $3; $$.desc = $4; }
        ;
dir:      /* nada */          { $$ = 0; }
        | ASC                 { $$ = 0; }
        | DESC                { $$ = 1; }
        ;

/* ---- UPDATE t SET c = expr, ... [WHERE cond] ----
 *     h[0]=updatecode h[1]=cuerpo h[2]=cond h[3]=fin h[4]=tabla        */
update:   UPDATE ident SET
              { $<inst>$ = code(updatecode);
                code4(STOP, STOP, STOP, (Inst)$2); }
          asiglist
              { code2(setcols, ARGI($5)); code(STOP); }   /* fin del cuerpo */
          where_opt
              { Inst *h = $<inst>4;
                h[1] = (Inst)(h + 5);     /* el cuerpo empieza tras la cabecera */
                h[2] = (Inst)$7;
                h[3] = (Inst)progp; }
        ;
asiglist: asig                { $$ = 1; }
        | asiglist ',' asig   { $$ = $1 + 1; }
        ;
asig:     ident EQ expr       { code2(namepush, (Inst)$1); }
        ;

/* ---- DELETE FROM t [WHERE cond] ----
 *     h[0]=deletecode h[1]=cond h[2]=fin h[3]=tabla                    */
delete:   DELETE FROM ident
              { $<inst>$ = code(deletecode);
                code3(STOP, STOP, (Inst)$3); }
          where_opt
              { Inst *h = $<inst>4;
                h[1] = (Inst)$5;
                h[2] = (Inst)progp; }
        ;

/* ---- extras de consulta del catalogo y depuracion ---- */
show:     SHOW TABLES         { code(showtables); }
        ;
describe: DESCRIBE ident      { code2(describecode, (Inst)$2); }
        ;
trace:    TRACE ON            { code2(settrace, ARGI(1)); }
        | TRACE OFF           { code2(settrace, ARGI(0)); }
        ;

/* ---- persistencia: SAVE 'archivo';  LOAD 'archivo'; ---- */
save:     SAVE STRING         { code2(savecode, (Inst)$2); }
        ;
load:     LOAD STRING         { code2(loadcode, (Inst)$2); }
        ;

/* ---- WHERE opcional: devuelve el inicio de su codigo (o 0) ---- */
where_opt: /* nada */         { $$ = 0; }
        | WHERE expr          { code(STOP); $$ = $2; }
        ;

/* ================= EXPRESIONES ================= */
/* Cada regla deja en $$ la direccion de su PRIMERA instruccion. */

ident:    IDENT | TABNAME ;

expr:     NUMBER              { $$ = code2(constpush, (Inst)$1); }
        | STRING              { $$ = code2(constpush, (Inst)$1); }
        | NULO                { $$ = code(nullpush); }
        | ident               { $$ = code2(colpush, (Inst)$1); }
        | '(' expr ')'        { $$ = $2; }
        | expr '+' expr       { code(add); }
        | expr '-' expr       { code(sub); }
        | expr '*' expr       { code(mul); }
        | expr '/' expr       { code(div_); }
        | '-' expr %prec UNARYMINUS   { $$ = $2; code(negate); }
        | expr GT expr        { code(gt); }
        | expr GE expr        { code(ge); }
        | expr LT expr        { code(lt); }
        | expr LE expr        { code(le); }
        | expr EQ expr        { code(eq); }
        | expr NE expr        { code(ne); }
        | expr AND expr       { code(and); }
        | expr OR expr        { code(or); }
        | NOT expr            { $$ = $2; code(not); }
        | expr IS NULO        { code(isnull); }
        | expr IS NOT NULO    { code(isnotnull); }
        ;
%%

/* ===================== fin de la gramatica ===================== */

char   *progname;                /* nombre del programa             */
int     lineno = 1;              /* linea actual (para errores)     */
jmp_buf inicio;                  /* para recuperarse de errores     */
char   *infile;                  /* nombre del archivo de entrada   */
FILE   *fin;                     /* archivo de entrada actual       */
char  **gargv;                   /* lista global de argumentos      */
int     gargc;
int     lexerr = 0;              /* el lexico ya aviso de un error  */
int     hubo_error = 0;          /* hubo error de sintaxis          */

/* ---------------- analizador lexico (a mano, como en hoc) -------- */

/* Texto de la sentencia actual: se guarda mientras se lee, para
 * escribirlo en el encabezado de salidas/consultaN.tbl              */
static char qbuf[2048];
static int  qlen = 0;
static int  qnueva = 1;                /* 1 = el siguiente token inicia sentencia */

static int lee(void)                   /* getc que ademas guarda el texto */
{
    int c = getc(fin);
    if (c != EOF && qlen < (int)sizeof(qbuf) - 1)
        qbuf[qlen++] = c;
    return c;
}

static void devuelve(int c)            /* ungetc que tambien lo quita     */
{
    if (c == EOF)
        return;
    ungetc(c, fin);
    if (qlen > 0)
        qlen--;
}

void nueva_sentencia(void)             /* lo llama run() tras cada ';'    */
{
    qnueva = 1;
}

char *texto_consulta(void)             /* la sentencia en una sola linea  */
{
    int i, k = 0;
    static char out[sizeof(qbuf)];
    for (i = 0; i < qlen; i++) {
        char c = qbuf[i];
        if (c == '\n' || c == '\r' || c == '\t')
            c = ' ';
        if (c == ' ' && (k == 0 || out[k - 1] == ' '))
            continue;                  /* colapsar espacios               */
        out[k++] = c;
    }
    while (k > 0 && out[k - 1] == ' ')
        k--;
    out[k] = '\0';
    return out;
}

static int follow(int expect, int ifyes, int ifno)  /* mira un caracter adelante */
{
    int c = lee();
    if (c == expect)
        return ifyes;
    devuelve(c);
    return ifno;
}

static int lexerror(char *msg)         /* error lexico: se avisa y se   */
{                                      /* devuelve un token invalido    */
    warning(msg, (char *)0);
    lexerr = 1;
    return '?';
}

int yylex(void)
{
    int c;

    for (;;) {                         /* saltar blancos y comentarios -- */
        while ((c = lee()) == ' ' || c == '\t' || c == '\r' || c == '\n')
            if (c == '\n')
                lineno++;
        if (c == '-') {
            int c2 = lee();
            if (c2 == '-') {           /* comentario hasta fin de linea */
                while ((c = lee()) != '\n' && c != EOF)
                    ;
                if (c == '\n')
                    lineno++;
                if (c == EOF)
                    return 0;
                continue;
            }
            devuelve(c2);
        }
        break;
    }
    if (c == EOF)
        return 0;
    if (qnueva) {                      /* primer token de la sentencia:   */
        qlen = 0;                      /* se descartan blancos y comentarios */
        qbuf[qlen++] = c;
        qnueva = 0;
    }

    if (isdigit(c)) {                  /* NUMERO: 12  o  3.14 */
        char nb[64];
        int k = 0;
        do {
            if (k < 62) nb[k++] = c;
            c = lee();
        } while (isdigit(c));
        if (c == '.') {
            nb[k++] = c;
            while (isdigit(c = lee()))
                if (k < 62) nb[k++] = c;
        }
        devuelve(c);
        nb[k] = '\0';
        yylval.sym = instalar_cte(NUMBER);
        yylval.sym->u.num = atof(nb);
        return NUMBER;
    }

    if (isalpha(c) || c == '_') {      /* IDENTIFICADOR o PALABRA CLAVE */
        Symbol *s;
        char sbuf[64], *p = sbuf;
        do {
            if (p >= sbuf + sizeof(sbuf) - 1)
                return lexerror("identificador demasiado largo");
            *p++ = tolower(c);         /* SQL no distingue mayusculas   */
            c = lee();
        } while (c != EOF && (isalnum(c) || c == '_'));
        devuelve(c);
        *p = '\0';
        if ((s = lookup(sbuf)) == 0)
            s = install(sbuf, UNDEF);
        yylval.sym = s;
        return s->type == UNDEF ? IDENT : s->type;
    }

    if (c == '\'') {                   /* CADENA 'texto'  ('' = comilla) */
        char sbuf[256];
        int k = 0;
        for (;;) {
            c = lee();
            if (c == '\'') {
                int c2 = lee();
                if (c2 == '\'') { c = '\''; }      /* comilla escapada   */
                else { devuelve(c2); break; }
            } else if (c == '\n' || c == EOF) {
                devuelve(c);
                lexerror("cadena sin cerrar");
                return ';';            /* damos por terminada la sentencia
                                          para no tragarnos la siguiente */
            }
            if (k >= (int)sizeof(sbuf) - 1)
                return lexerror("cadena demasiado larga");
            sbuf[k++] = c;
        }
        sbuf[k] = '\0';
        yylval.sym = instalar_cte(STRING);
        yylval.sym->u.str = strcpy((char *)emalloc(k + 1), sbuf);
        return STRING;
    }

    switch (c) {                       /* OPERADORES de 1 o 2 caracteres */
    case '=':  return EQ;
    case '<':  { int c2 = lee();
                 if (c2 == '=') return LE;
                 if (c2 == '>') return NE;
                 devuelve(c2); return LT; }
    case '>':  return follow('=', GE, GT);
    case '!':  return follow('=', NE, '!');
    default:   return c;               /* ( ) , ; + - * /  etc.         */
    }
}

/* ---------------- errores ---------------- */

void yyerror(char *s)                  /* error de sintaxis (lo llama yacc) */
{
    hubo_error = 1;
    if (!lexerr)
        warning("error de sintaxis", (char *)0);
}

void warning(char *s, char *t)
{
    fprintf(stderr, "%s: %s", progname, s);
    if (t)
        fprintf(stderr, " '%s'", t);
    if (infile)
        fprintf(stderr, " en %s", infile);
    fprintf(stderr, " (linea %d)\n", lineno);
}

void execerror(char *s, char *t)       /* error de EJECUCION: se aborta   */
{                                      /* solo la sentencia actual        */
    warning(s, t);
    longjmp(inicio, 0);
}

/* ---------------- programa principal (igual que hoc) ---------------- */

int moreinput(void)
{
    if (gargc-- <= 0)
        return 0;
    if (fin && fin != stdin)
        fclose(fin);
    infile = *gargv++;
    lineno = 1;
    if (strcmp(infile, "-") == 0) {
        fin = stdin;
        infile = 0;
    } else if ((fin = fopen(infile, "r")) == NULL) {
        fprintf(stderr, "%s: no puedo abrir %s\n", progname, infile);
        return moreinput();
    }
    return 1;
}

static int interactivo(void)
{
    return fin == stdin && isatty(fileno(stdin));
}

char *cargar_pendiente = 0;            /* lo pone LOAD; lo atiende run()  */
int   silencio = 0;                    /* 1 = sin mensajes de estado      */
static int carga_fallida = 0;          /* un error aborto el LOAD         */

void run(void);

/* LOAD: ejecuta otro archivo como si fuera un script, y regresa al
 * archivo original.  Se guarda y restaura todo el estado de entrada.  */
static void incluir(char *nombre)
{
    FILE *f = fopen(nombre, "r");
    FILE *fin0 = fin;
    char *infile0 = infile;
    int   linea0 = lineno, silencio0 = silencio;
    jmp_buf guardado;

    if (f == NULL) {
        warning("no puedo abrir el archivo", nombre);
        return;
    }
    memcpy(guardado, inicio, sizeof(jmp_buf));
    fin = f;
    infile = nombre;
    lineno = 1;
    silencio = 1;
    carga_fallida = 0;
    run();                             /* mismo ciclo, otro archivo       */
    fclose(f);
    fin = fin0;
    infile = infile0;
    lineno = linea0;
    silencio = silencio0;
    memcpy(inicio, guardado, sizeof(jmp_buf));
    if (carga_fallida)
        printf("Carga interrumpida por un error en '%s'.\n", nombre);
    else
        printf("Archivo '%s' cargado.\n", nombre);
    carga_fallida = 0;
}

void run(void)                         /* ejecutar hasta fin de archivo   */
{
    if (setjmp(inicio) != 0) {         /* aqui se vuelve tras un error    */
        if (silencio) {                /* dentro de un LOAD: se aborta    */
            carga_fallida = 1;
            hubo_error = 0;
            lexerr = 0;
            return;
        }
    }
    initcode();
    nueva_sentencia();
    for (;;) {
        if (interactivo()) {
            printf("sql> ");
            fflush(stdout);
        }
        if (!yyparse())                /* 0 = fin de archivo              */
            break;
        if (!hubo_error) {
            if (trace)
                listar_codigo();       /* muestra el codigo generado      */
            execute(prog);             /* ejecuta la maquina de pila      */
            if (cargar_pendiente) {    /* una sentencia LOAD              */
                char *arch = cargar_pendiente;
                cargar_pendiente = 0;
                incluir(arch);
            }
        }
        hubo_error = 0;
        lexerr = 0;
        initcode();
        nueva_sentencia();
    }
}

int main(int argc, char **argv)
{
    static char *stdinonly[] = { "-" };
    int i = 1;

    progname = argv[0];
    if (argc > 1 && strcmp(argv[1], "-t") == 0) {   /* -t : traza activa */
        trace = 1;
        i = 2;
    }
    if (i >= argc) {                   /* sin archivos: leer de teclado   */
        gargv = stdinonly;
        gargc = 1;
    } else {
        gargv = argv + i;
        gargc = argc - i;
    }
    init();
    while (moreinput()) {
        if (interactivo())
            printf("MiniSQL  (sentencias terminadas en ';', Ctrl-D para salir)\n");
        run();
    }
    return 0;
}
