/* code.c  --  Maquina de pila de MiniSQL  (equivalente a code.c de hoc)
 *
 *   - code()      : genera codigo (lo llama la gramatica)
 *   - execute()   : ejecuta el codigo generado
 *   - push/pop    : la pila de datos
 *   - instrucciones: operadores (add, gt, and...) y sentencias SQL
 *
 * Idea clave: WHERE se compila a codigo, y SELECT/UPDATE/DELETE lo
 * ejecutan UNA VEZ POR FILA, igual que whilecode() ejecuta la condicion
 * de un while en cada vuelta.                                         */
#include "sql.h"
#include "y.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#define NSTACK 256
#define NPROG  4000
#define S(n)   ((n) == 1 ? "" : "s")           /* plural en mensajes */
#define MSG    if (!silencio) printf           /* mensajes de estado (se apagan en LOAD) */

static Datum  stack[NSTACK];                   /* la pila             */
static Datum *stackp;                          /* siguiente lugar libre */
Inst   prog[NPROG];                            /* la "maquina": codigo generado */
Inst  *progp;                                  /* siguiente lugar libre para generar */
Inst  *pc;                                     /* contador de programa */
int    trace = 0;                              /* 1 = mostrar traza    */
static int nivel = 0;                          /* anidamiento (para la traza) */

/* Contexto de la fila que se esta evaluando (lo usa colpush) */
static Tabla *cur_tabla = 0;
static Fila  *cur_fila  = 0;
static int    simulando = 0;                   /* 1 = UPDATE en pasada de prueba */

/* ================================================================== */
/*  Pila, generacion de codigo y ejecucion                             */
/* ================================================================== */

void initcode(void)                            /* preparar para una sentencia */
{
    progp = prog;
    stackp = stack;
    cur_tabla = 0;
    cur_fila = 0;
    simulando = 0;
    nivel = 0;
}

static void push(Datum d)
{
    if (stackp >= &stack[NSTACK])
        execerror("pila llena", (char *)0);
    *stackp++ = d;
}

static Datum pop(void)
{
    if (stackp == stack)
        execerror("pila vacia", (char *)0);
    return *--stackp;
}

Inst *code(Inst f)                             /* instalar una instruccion u operando */
{
    Inst *oprogp = progp;
    if (progp >= &prog[NPROG])
        execerror("programa demasiado grande", (char *)0);
    *progp++ = f;
    return oprogp;
}

static void traza(Inst *p);

void execute(Inst *p)                          /* ejecutar hasta STOP */
{
    nivel++;
    for (pc = p; *pc != STOP; ) {
        Inst f = *pc;
        if (trace)
            traza(pc);
        pc++;                                  /* pc ya apunta a los operandos */
        (*f)();
    }
    nivel--;
}

/* ================================================================== */
/*  Utilidades de valores                                              */
/* ================================================================== */

static Datum numero(double x)
{
    Datum d; d.tipo = V_NUM; d.num = x; d.str = 0; return d;
}
static Datum nulo(void)
{
    Datum d; d.tipo = V_NULL; d.num = 0; d.str = 0; return d;
}

static Datum copiar(Datum d)                   /* las celdas son duenas de sus cadenas */
{
    if (d.tipo == V_STR)
        d.str = strcpy((char *)emalloc(strlen(d.str) + 1), d.str);
    return d;
}
static void liberar(Datum d)
{
    if (d.tipo == V_STR)
        free(d.str);
}

static const char *texto(Datum d, char *buf)   /* valor -> texto imprimible */
{
    if (d.tipo == V_NULL) return "NULL";
    if (d.tipo == V_STR)  return d.str;
    sprintf(buf, "%.10g", d.num);
    return buf;
}

static int verdad(Datum d)                     /* valor -> condicion */
{
    if (d.tipo == V_STR)
        execerror("la condicion debe ser numerica o logica", (char *)0);
    return d.tipo == V_NUM && d.num != 0.0;
}

static int indice_col(Tabla *t, char *nombre)  /* -1 si no existe */
{
    int i;
    for (i = 0; i < t->ncols; i++)
        if (strcmp(t->cols[i].nombre, nombre) == 0)
            return i;
    return -1;
}

static Tabla *obtener_tabla(Symbol *s)
{
    if (s->type != TABNAME)
        execerror("la tabla no existe", s->name);
    return s->u.tabla;
}

static void validar(Columna *c, Datum d)       /* chequeo de tipos de columna */
{
    if (d.tipo == V_NULL)
        return;
    if (c->tipo == C_TEXT) {
        if (d.tipo != V_STR)
            execerror("la columna espera TEXT", c->nombre);
    } else {
        if (d.tipo != V_NUM)
            execerror("la columna espera un numero", c->nombre);
        if (c->tipo == C_INT && d.num != floor(d.num))
            execerror("la columna INT espera un entero", c->nombre);
    }
}

static void liberar_fila(Tabla *t, Fila *f)
{
    int i;
    for (i = 0; i < t->ncols; i++)
        liberar(f->celdas[i]);
    free(f->celdas);
    free(f);
}

/* Evalua la condicion (codigo) para una fila: devuelve 1 si cumple.
 * cond == 0 significa "sin WHERE": todas las filas cumplen.           */
static int fila_cumple(Inst *cond, Tabla *t, Fila *f)
{
    if (cond == 0)
        return 1;
    cur_tabla = t;
    cur_fila = f;
    execute(cond);                             /* deja 0 o 1 en la pila */
    return verdad(pop());
}

/* ================================================================== */
/*  Instrucciones de pila / operandos                                  */
/* ================================================================== */

void constpush(void)                           /* mete numero o texto constante */
{
    Symbol *s = (Symbol *)*pc++;
    Datum d;
    if (s->type == NUMBER) {
        d = numero(s->u.num);
    } else {
        d.tipo = V_STR; d.num = 0; d.str = s->u.str;
    }
    push(d);
}

void nullpush(void)
{
    push(nulo());
}

void namepush(void)                            /* mete un NOMBRE (de tabla/columna) como texto */
{
    Symbol *s = (Symbol *)*pc++;
    Datum d;
    d.tipo = V_STR; d.num = 0; d.str = s->name;
    push(d);
}

void typepush(void)                            /* mete un tipo de columna */
{
    push(numero((double)LEEI(*pc++)));
}

void colpush(void)                             /* mete el valor de una columna de la fila actual */
{
    Symbol *s = (Symbol *)*pc++;
    int i;
    if (cur_tabla == 0 || cur_fila == 0)
        execerror("aqui no se pueden usar columnas", s->name);
    i = indice_col(cur_tabla, s->name);
    if (i < 0)
        execerror("columna desconocida", s->name);
    push(cur_fila->celdas[i]);
}

/* ================================================================== */
/*  Operadores (sacan operandos de la pila y meten el resultado)       */
/* ================================================================== */

static void aritmetica(char op)
{
    Datum b = pop(), a = pop();
    if (a.tipo == V_NULL || b.tipo == V_NULL) {    /* NULL contagia */
        push(nulo());
        return;
    }
    if (a.tipo != V_NUM || b.tipo != V_NUM)
        execerror("la aritmetica solo opera con numeros", (char *)0);
    switch (op) {
    case '+': push(numero(a.num + b.num)); break;
    case '-': push(numero(a.num - b.num)); break;
    case '*': push(numero(a.num * b.num)); break;
    case '/':
        if (b.num == 0.0)
            execerror("division entre cero", (char *)0);
        push(numero(a.num / b.num));
        break;
    }
}
void add(void)  { aritmetica('+'); }
void sub(void)  { aritmetica('-'); }
void mul(void)  { aritmetica('*'); }
void div_(void) { aritmetica('/'); }

void negate(void)
{
    Datum a = pop();
    if (a.tipo == V_NULL) { push(nulo()); return; }
    if (a.tipo != V_NUM)
        execerror("el menos unario solo opera con numeros", (char *)0);
    push(numero(-a.num));
}

enum { OP_GT, OP_GE, OP_LT, OP_LE, OP_EQ, OP_NE };

static void comparar(int op)
{
    Datum b = pop(), a = pop();
    int c, r = 0;
    if (a.tipo == V_NULL || b.tipo == V_NULL) {    /* con NULL nada se cumple */
        push(numero(0));
        return;
    }
    if (a.tipo != b.tipo)
        execerror("no se puede comparar un numero con un texto", (char *)0);
    if (a.tipo == V_NUM)
        c = (a.num > b.num) - (a.num < b.num);
    else
        c = strcmp(a.str, b.str);
    switch (op) {
    case OP_GT: r = c >  0; break;
    case OP_GE: r = c >= 0; break;
    case OP_LT: r = c <  0; break;
    case OP_LE: r = c <= 0; break;
    case OP_EQ: r = c == 0; break;
    case OP_NE: r = c != 0; break;
    }
    push(numero((double)r));
}
void gt(void) { comparar(OP_GT); }
void ge(void) { comparar(OP_GE); }
void lt(void) { comparar(OP_LT); }
void le(void) { comparar(OP_LE); }
void eq(void) { comparar(OP_EQ); }
void ne(void) { comparar(OP_NE); }

void and(void)
{
    Datum b = pop(), a = pop();
    push(numero((double)(verdad(a) && verdad(b))));
}
void or(void)
{
    Datum b = pop(), a = pop();
    push(numero((double)(verdad(a) || verdad(b))));
}
void not(void)
{
    Datum a = pop();
    push(numero((double)(!verdad(a))));
}
void isnull(void)
{
    Datum a = pop();
    push(numero((double)(a.tipo == V_NULL)));
}
void isnotnull(void)
{
    Datum a = pop();
    push(numero((double)(a.tipo != V_NULL)));
}

/* ================================================================== */
/*  Sentencias SQL                                                     */
/* ================================================================== */

/* CREATE TABLE: en la pila estan (nombre, tipo) de cada columna.
 * Operandos: [0]=simbolo de la tabla  [1]=numero de columnas          */
void createcode(void)
{
    Symbol *s = (Symbol *)pc[0];
    int n = LEEI(pc[1]);
    Columna cols[MAXCOLS];
    Tabla *t;
    int i, j;
    pc += 2;

    if (s->type == TABNAME)
        execerror("la tabla ya existe", s->name);
    if (n > MAXCOLS)
        execerror("demasiadas columnas", s->name);
    for (i = n - 1; i >= 0; i--) {             /* la ultima columna esta arriba */
        Datum tp = pop();
        Datum nm = pop();
        cols[i].tipo = (int)tp.num;
        cols[i].nombre = nm.str;
    }
    for (i = 0; i < n; i++)
        for (j = 0; j < i; j++)
            if (strcmp(cols[i].nombre, cols[j].nombre) == 0)
                execerror("columna repetida", cols[i].nombre);

    t = (Tabla *)emalloc(sizeof(Tabla));
    t->nombre = s->name;
    t->ncols = n;
    for (i = 0; i < n; i++)
        t->cols[i] = cols[i];
    s->type = TABNAME;                         /* ahora el simbolo ES una tabla */
    s->u.tabla = t;
    MSG("Tabla '%s' creada.\n", s->name);
}

/* DROP TABLE.  Operandos: [0]=simbolo de la tabla */
void dropcode(void)
{
    Symbol *s = (Symbol *)*pc++;
    Tabla *t = obtener_tabla(s);
    Fila *f, *sig;
    for (f = t->filas; f; f = sig) {
        sig = f->sig;
        liberar_fila(t, f);
    }
    free(t);
    s->type = UNDEF;
    s->u.tabla = 0;
    MSG("Tabla '%s' eliminada.\n", s->name);
}

/* INSERT.  En la pila: [nombres de columnas][valores].
 * Operandos: [0]=tabla  [1]=cuantos nombres (0 = todas)  [2]=cuantos valores */
void insertcode(void)
{
    Symbol *s = (Symbol *)pc[0];
    int nnom = LEEI(pc[1]), nval = LEEI(pc[2]);
    Tabla *t;
    Datum vals[MAXCOLS];
    char *nom[MAXCOLS];
    int idx[MAXCOLS], i, j;
    Fila *f;
    pc += 3;

    t = obtener_tabla(s);
    if (nval > MAXCOLS || nnom > MAXCOLS)
        execerror("demasiados valores", t->nombre);
    for (i = nval - 1; i >= 0; i--)
        vals[i] = pop();
    for (i = nnom - 1; i >= 0; i--)
        nom[i] = pop().str;

    if (nnom == 0) {                           /* INSERT ... VALUES (...) */
        if (nval != t->ncols)
            execerror("numero de valores incorrecto para la tabla", t->nombre);
        for (i = 0; i < nval; i++)
            idx[i] = i;
    } else {                                   /* INSERT ... (cols) VALUES (...) */
        if (nnom != nval)
            execerror("distinto numero de columnas y de valores", (char *)0);
        for (i = 0; i < nnom; i++) {
            idx[i] = indice_col(t, nom[i]);
            if (idx[i] < 0)
                execerror("columna desconocida", nom[i]);
            for (j = 0; j < i; j++)
                if (idx[j] == idx[i])
                    execerror("columna repetida", nom[i]);
        }
    }
    for (i = 0; i < nval; i++)                 /* validar ANTES de modificar */
        validar(&t->cols[idx[i]], vals[i]);

    f = (Fila *)emalloc(sizeof(Fila));
    f->celdas = (Datum *)emalloc(t->ncols * sizeof(Datum));   /* todo NULL */
    for (i = 0; i < nval; i++)
        f->celdas[idx[i]] = copiar(vals[i]);
    if (t->ultima) t->ultima->sig = f; else t->filas = f;
    t->ultima = f;
    f->seq = t->nseq++;
    t->nfilas++;
    MSG("1 fila insertada.\n");
}

/* ---- impresion del resultado de SELECT ---- */

static int ancho(const char *s)                /* ancho visible (cuenta letras UTF-8) */
{
    int n = 0;
    for (; *s; s++)
        if (((unsigned char)*s & 0xC0) != 0x80)
            n++;
    return n;
}

static void celda_txt(FILE *fp, const char *s, int w, int izquierda)
{
    int pad = w - ancho(s), i;
    fputc(' ', fp);
    if (!izquierda) for (i = 0; i < pad; i++) fputc(' ', fp);
    fputs(s, fp);
    if (izquierda)  for (i = 0; i < pad; i++) fputc(' ', fp);
    fputs(" |", fp);
}

static void separador(FILE *fp, int *w, int n)
{
    int j, k;
    fputc('+', fp);
    for (j = 0; j < n; j++) {
        for (k = 0; k < w[j] + 2; k++) fputc('-', fp);
        fputc('+', fp);
    }
    fputc('\n', fp);
}

/* Imprime el resultado de un SELECT como tabla con bordes en fp
 * (stdout o el archivo .tbl): asi la pantalla y el archivo son iguales.
 * contar = 1 para COUNT(*): una sola celda con nsel.                  */
static void imprimir_resultado(FILE *fp, Tabla *t, int *idx, int n,
                               Fila **sel, int nsel, int contar)
{
    int w[MAXCOLS], i, j;
    char buf[40];

    if (contar) {
        sprintf(buf, "%d", nsel);
        w[0] = ancho(buf) > 5 ? ancho(buf) : 5;
        separador(fp, w, 1);
        fputc('|', fp); celda_txt(fp, "count", w[0], 1); fputc('\n', fp);
        separador(fp, w, 1);
        fputc('|', fp); celda_txt(fp, buf, w[0], 0);     fputc('\n', fp);
        separador(fp, w, 1);
        fprintf(fp, "(1 fila)\n");
        return;
    }
    for (j = 0; j < n; j++) {                  /* anchos de columna */
        w[j] = ancho(t->cols[idx[j]].nombre);
        for (i = 0; i < nsel; i++) {
            int k = ancho(texto(sel[i]->celdas[idx[j]], buf));
            if (k > w[j]) w[j] = k;
        }
    }
    separador(fp, w, n);
    fputc('|', fp);
    for (j = 0; j < n; j++)
        celda_txt(fp, t->cols[idx[j]].nombre, w[j], 1);
    fputc('\n', fp);
    separador(fp, w, n);
    for (i = 0; i < nsel; i++) {
        fputc('|', fp);
        for (j = 0; j < n; j++)
            celda_txt(fp, texto(sel[i]->celdas[idx[j]], buf), w[j],
                      t->cols[idx[j]].tipo == C_TEXT);
        fputc('\n', fp);
    }
    separador(fp, w, n);
    fprintf(fp, "(%d fila%s)\n", nsel, S(nsel));
}

/* Comparador para ORDER BY: NULL va primero; empates por orden de insercion */
static int ord_idx, ord_desc;

static int cmp_filas(const void *a, const void *b)
{
    Fila *x = *(Fila **)a, *y = *(Fila **)b;
    Datum dx = x->celdas[ord_idx], dy = y->celdas[ord_idx];
    int r;
    if (dx.tipo == V_NULL || dy.tipo == V_NULL)
        r = (dx.tipo != V_NULL) - (dy.tipo != V_NULL);
    else if (dx.tipo == V_NUM)
        r = (dx.num > dy.num) - (dx.num < dy.num);
    else
        r = strcmp(dx.str, dy.str);
    if (ord_desc)
        r = -r;
    if (r == 0)
        r = (x->seq > y->seq) - (x->seq < y->seq);
    return r;
}

/* ---- resultado de cada SELECT en salidas/consultaN.tbl ----
 * Formato: un encabezado (numero, fecha, tabla y texto de la consulta)
 * y despues la misma tabla con bordes que se ve en pantalla.          */
#define DIR_SALIDAS "salidas"
static int nconsulta = -1;                     /* -1 = aun no se calcula */

static int siguiente_consulta(void)            /* continua la numeracion */
{
    DIR *d;
    struct dirent *e;
    int n;
    if (nconsulta < 0) {
        nconsulta = 0;
        mkdir(DIR_SALIDAS, 0755);              /* si ya existe, no pasa nada */
        if ((d = opendir(DIR_SALIDAS)) != NULL) {
            while ((e = readdir(d)) != NULL)
                if (sscanf(e->d_name, "consulta%d.tbl", &n) == 1 && n > nconsulta)
                    nconsulta = n;
            closedir(d);
        }
    }
    return ++nconsulta;
}

static void raya(FILE *fp)
{
    int i;
    for (i = 0; i < 64; i++) fputc('=', fp);
    fputc('\n', fp);
}

static void guardar_tbl(Tabla *t, int *idx, int n, Fila **sel, int nsel, int contar)
{
    char nombre[64], fecha[32];
    time_t ahora = time(0);
    FILE *fp;
    int k = siguiente_consulta();

    sprintf(nombre, "%s/consulta%d.tbl", DIR_SALIDAS, k);
    if ((fp = fopen(nombre, "w")) == NULL) {
        warning("no puedo escribir el archivo", nombre);
        return;
    }
    strftime(fecha, sizeof(fecha), "%Y-%m-%d %H:%M:%S", localtime(&ahora));
    raya(fp);
    fprintf(fp, " MiniSQL - Consulta %d\n", k);
    fprintf(fp, " Fecha    : %s\n", fecha);
    fprintf(fp, " Tabla    : %s\n", t->nombre);
    fprintf(fp, " Consulta : %s\n", texto_consulta());
    raya(fp);
    fputc('\n', fp);
    imprimir_resultado(fp, t, idx, n, sel, nsel, contar);
    fclose(fp);
    MSG("Resultado guardado en %s\n", nombre);
}

/* SELECT.  En la pila: nombres de las columnas pedidas.
 * Operandos: [0]=codigo de WHERE (o 0)  [1]=fin  [2]=tabla  [3]=ncols
 *            [4]=columna de ORDER BY (o 0)  [5]=1 si DESC
 * (ncols = 0 significa  *   y   ncols = -1 significa  COUNT(*) )      */
void selectcode(void)
{
    Inst *cond = (Inst *)pc[0], *fin = (Inst *)pc[1];
    Symbol *s = (Symbol *)pc[2], *ordcol = (Symbol *)pc[4];
    int ncols = LEEI(pc[3]), desc = LEEI(pc[5]);
    Tabla *t;
    Fila *f, **sel;
    char *nom[MAXCOLS];
    int idx[MAXCOLS], n, nsel = 0, i;

    t = obtener_tabla(s);
    if (ncols > MAXCOLS)
        execerror("demasiadas columnas", (char *)0);
    if (ncols == 0) {                          /* SELECT * */
        n = t->ncols;
        for (i = 0; i < n; i++) idx[i] = i;
    } else if (ncols > 0) {
        n = ncols;
        for (i = n - 1; i >= 0; i--)
            nom[i] = pop().str;
        for (i = 0; i < n; i++) {
            idx[i] = indice_col(t, nom[i]);
            if (idx[i] < 0)
                execerror("columna desconocida", nom[i]);
        }
    } else {
        n = 0;                                 /* COUNT(*) */
    }
    if (ordcol) {
        ord_idx = indice_col(t, ordcol->name);
        if (ord_idx < 0)
            execerror("columna desconocida", ordcol->name);
        ord_desc = desc;
    }

    /* como WHILE: recorrer filas y evaluar la condicion en cada una */
    sel = (Fila **)emalloc((t->nfilas + 1) * sizeof(Fila *));
    for (f = t->filas; f; f = f->sig)
        if (fila_cumple(cond, t, f))
            sel[nsel++] = f;
    cur_tabla = 0;
    cur_fila = 0;

    if (ncols < 0) {                           /* COUNT(*): una sola celda */
        imprimir_resultado(stdout, t, idx, 0, sel, nsel, 1);
        guardar_tbl(t, idx, 0, sel, nsel, 1);
        free(sel);
        pc = fin;
        return;
    }
    if (ordcol)
        qsort(sel, nsel, sizeof(Fila *), cmp_filas);

    imprimir_resultado(stdout, t, idx, n, sel, nsel, 0);
    guardar_tbl(t, idx, n, sel, nsel, 0);
    free(sel);
    pc = fin;                                  /* seguir con la siguiente sentencia */
}

/* SET del UPDATE: en la pila vienen (valor, nombre) por cada asignacion.
 * Primero se calculan TODOS los valores y luego se asignan, asi
 * "SET a = b, b = a" intercambia bien.  Operandos: [0]=cuantas asignaciones */
void setcols(void)
{
    int n = LEEI(*pc++);
    Datum val[MAXCOLS], nuevo[MAXCOLS];
    int idx[MAXCOLS], i;

    if (n > MAXCOLS)
        execerror("demasiadas asignaciones", (char *)0);
    for (i = n - 1; i >= 0; i--) {
        Datum nm = pop();
        val[i] = pop();
        idx[i] = indice_col(cur_tabla, nm.str);
        if (idx[i] < 0)
            execerror("columna desconocida", nm.str);
        validar(&cur_tabla->cols[idx[i]], val[i]);
    }
    if (simulando)                             /* pasada de prueba: no escribir */
        return;
    for (i = 0; i < n; i++)
        nuevo[i] = copiar(val[i]);
    for (i = 0; i < n; i++) {
        liberar(cur_fila->celdas[idx[i]]);
        cur_fila->celdas[idx[i]] = nuevo[i];
    }
}

/* UPDATE.  Operandos: [0]=cuerpo (asignaciones)  [1]=WHERE (o 0)  [2]=fin  [3]=tabla
 * Se recorre DOS veces: la 1a solo valida (si hay error no se toca nada),
 * la 2a aplica los cambios.                                           */
void updatecode(void)
{
    Inst *cuerpo = (Inst *)pc[0], *cond = (Inst *)pc[1], *fin = (Inst *)pc[2];
    Symbol *s = (Symbol *)pc[3];
    Tabla *t = obtener_tabla(s);
    Fila *f;
    int pasada, n = 0;

    for (pasada = 0; pasada < 2; pasada++) {
        simulando = (pasada == 0);
        n = 0;
        for (f = t->filas; f; f = f->sig)
            if (fila_cumple(cond, t, f)) {
                cur_tabla = t;
                cur_fila = f;
                execute(cuerpo);               /* calcula y asigna las columnas */
                n++;
            }
    }
    simulando = 0;
    cur_tabla = 0;
    cur_fila = 0;
    MSG("%d fila%s actualizada%s.\n", n, S(n), S(n));
    pc = fin;
}

/* DELETE.  Operandos: [0]=WHERE (o 0)  [1]=fin  [2]=tabla
 * Tambien en dos pasadas: primero se marcan, luego se borran.          */
void deletecode(void)
{
    Inst *cond = (Inst *)pc[0], *fin = (Inst *)pc[1];
    Symbol *s = (Symbol *)pc[2];
    Tabla *t = obtener_tabla(s);
    Fila *f, *prev = 0, *sig;
    int n = 0;

    for (f = t->filas; f; f = f->sig)          /* pasada 1: marcar */
        f->marca = fila_cumple(cond, t, f);
    cur_tabla = 0;
    cur_fila = 0;
    for (f = t->filas; f; f = sig) {           /* pasada 2: desligar y liberar */
        sig = f->sig;
        if (f->marca) {
            if (prev) prev->sig = sig; else t->filas = sig;
            if (t->ultima == f) t->ultima = prev;
            liberar_fila(t, f);
            t->nfilas--;
            n++;
        } else {
            prev = f;
        }
    }
    MSG("%d fila%s eliminada%s.\n", n, S(n), S(n));
    pc = fin;
}

/* ---- SHOW TABLES / DESCRIBE: consultan el catalogo ---- */

static int cmp_simbolos(const void *a, const void *b)
{
    return strcmp((*(Symbol **)a)->name, (*(Symbol **)b)->name);
}

/* Devuelve (en memoria nueva) los simbolos que son tablas, ordenados por nombre */
static Symbol **tablas_ordenadas(int *n)
{
    Symbol *sp, **v;
    int i = 0;
    *n = 0;
    for (sp = symlist; sp; sp = sp->next)
        if (sp->type == TABNAME) (*n)++;
    v = (Symbol **)emalloc((*n + 1) * sizeof(Symbol *));
    for (sp = symlist; sp; sp = sp->next)
        if (sp->type == TABNAME) v[i++] = sp;
    qsort(v, *n, sizeof(Symbol *), cmp_simbolos);
    return v;
}

void showtables(void)
{
    Symbol **v;
    int n, i;
    v = tablas_ordenadas(&n);
    if (n == 0) {
        printf("No hay tablas.\n");
    } else {
        printf("Tablas:\n");
        for (i = 0; i < n; i++) {
            Tabla *t = v[i]->u.tabla;
            printf("  %-16s (%d columna%s, %d fila%s)\n", t->nombre,
                   t->ncols, S(t->ncols), t->nfilas, S(t->nfilas));
        }
    }
    free(v);
}

static char *nombres_tipo[] = { "", "INT", "FLOAT", "TEXT" };

/* SAVE 'archivo': escribe la base como un script SQL (CREATE + INSERT),
 * que despues se recupera con LOAD.  Operandos: [0]=constante (nombre)  */
void savecode(void)
{
    Symbol *c = (Symbol *)*pc++;
    FILE *fp = fopen(c->u.str, "w");
    Symbol **v;
    int n, i, j;
    Fila *f;
    char buf[40], *p;

    if (fp == NULL)
        execerror("no puedo escribir el archivo", c->u.str);
    v = tablas_ordenadas(&n);
    fprintf(fp, "-- respaldo de MiniSQL (se recupera con LOAD)\n");
    for (i = 0; i < n; i++) {
        Tabla *t = v[i]->u.tabla;
        fprintf(fp, "CREATE TABLE %s (", t->nombre);
        for (j = 0; j < t->ncols; j++)
            fprintf(fp, "%s%s %s", j ? ", " : "", t->cols[j].nombre,
                    nombres_tipo[t->cols[j].tipo]);
        fprintf(fp, ");\n");
        for (f = t->filas; f; f = f->sig) {
            fprintf(fp, "INSERT INTO %s VALUES (", t->nombre);
            for (j = 0; j < t->ncols; j++) {
                Datum d = f->celdas[j];
                if (j) fprintf(fp, ", ");
                if (d.tipo == V_NULL) {
                    fprintf(fp, "NULL");
                } else if (d.tipo == V_NUM) {
                    sprintf(buf, "%.15g", d.num);
                    fprintf(fp, "%s", buf);
                } else {
                    fputc('\'', fp);
                    for (p = d.str; *p; p++) {
                        if (*p == '\'') fputc('\'', fp);   /* '' = comilla */
                        fputc(*p, fp);
                    }
                    fputc('\'', fp);
                }
            }
            fprintf(fp, ");\n");
        }
    }
    fclose(fp);
    printf("Base guardada en '%s' (%d tabla%s).\n", c->u.str, n, S(n));
    free(v);
}

/* LOAD 'archivo': solo anota el nombre; run() (en sql.y) lo ejecuta
 * como script cuando termina esta sentencia.                          */
void loadcode(void)
{
    Symbol *c = (Symbol *)*pc++;
    cargar_pendiente = c->u.str;
}

void describecode(void)
{
    Symbol *s = (Symbol *)*pc++;
    Tabla *t = obtener_tabla(s);
    int i;
    printf("Tabla %s\n", t->nombre);
    for (i = 0; i < t->ncols; i++)
        printf("  %-16s %s\n", t->cols[i].nombre, nombres_tipo[t->cols[i].tipo]);
}

void settrace(void)
{
    trace = LEEI(*pc++);
    printf("Traza %s.\n", trace ? "activada" : "desactivada");
}

/* ================================================================== */
/*  Depuracion: listado del codigo generado y traza de ejecucion       */
/* ================================================================== */

/* Para cada instruccion: nombre y "firma" de sus operandos en linea
 *   S=tabla  N=nombre  C=constante  I=entero  P=direccion de codigo  */
static struct { Inst f; char *nombre; char *ops; } tabla_inst[] = {
    { constpush,    "constpush",  "C"    }, { nullpush,   "nullpush",  ""     },
    { namepush,     "namepush",   "N"    }, { typepush,   "typepush",  "I"    },
    { colpush,      "colpush",    "N"    },
    { add,          "add",        ""     }, { sub,        "sub",       ""     },
    { mul,          "mul",        ""     }, { div_,       "div",       ""     },
    { negate,       "negate",     ""     },
    { gt,           "gt",         ""     }, { ge,         "ge",        ""     },
    { lt,           "lt",         ""     }, { le,         "le",        ""     },
    { eq,           "eq",         ""     }, { ne,         "ne",        ""     },
    { and,          "and",        ""     }, { or,         "or",        ""     },
    { not,          "not",        ""     },
    { isnull,       "isnull",     ""     }, { isnotnull,  "isnotnull", ""     },
    { createcode,   "create",     "SI"   }, { dropcode,   "drop",      "S"    },
    { insertcode,   "insert",     "SII"  }, { selectcode, "select",    "PPSIOI" },
    { updatecode,   "update",     "PPPS" }, { deletecode, "delete",    "PPS"  },
    { setcols,      "setcols",    "I"    }, { showtables, "showtables",""     },
    { describecode, "describe",   "S"    }, { settrace,   "settrace",  "I"    },
    { savecode,     "save",       "C"    }, { loadcode,   "load",      "C"    },
    { 0, 0, 0 }
};

static int buscar_inst(Inst f)
{
    int i;
    for (i = 0; tabla_inst[i].f; i++)
        if (tabla_inst[i].f == f)
            return i;
    return -1;
}

void listar_codigo(void)                       /* muestra prog[] ya generado */
{
    Inst *p = prog;
    printf("--- codigo generado ---\n");
    while (p < progp) {
        int k, dir = (int)(p - prog);
        char *o;
        if (*p == STOP) {
            printf("%04d  STOP\n", dir);
            p++;
            continue;
        }
        k = buscar_inst(*p);
        if (k < 0) {
            printf("%04d  ???\n", dir);
            p++;
            continue;
        }
        printf("%04d  ", dir);
        printf(*tabla_inst[k].ops ? "%-10s" : "%s", tabla_inst[k].nombre);
        p++;
        for (o = tabla_inst[k].ops; *o; o++, p++) {
            switch (*o) {
            case 'S': case 'N':
                printf(" %s", ((Symbol *)*p)->name);
                break;
            case 'O':                          /* simbolo opcional */
                printf(" %s", *p ? ((Symbol *)*p)->name : "-");
                break;
            case 'C': {
                Symbol *c = (Symbol *)*p;
                if (c->type == NUMBER) printf(" %.10g", c->u.num);
                else                   printf(" '%s'", c->u.str);
                break; }
            case 'I':
                printf(" %d", LEEI(*p));
                break;
            case 'P':
                if (*p == STOP) printf(" -");
                else            printf(" @%04d", (int)((Inst *)*p - prog));
                break;
            }
        }
        printf("\n");
    }
    printf("-----------------------\n");
}

static void traza(Inst *p)                     /* una linea por instruccion ejecutada */
{
    int k = buscar_inst(*p);
    Datum *d;
    char buf[40];
    printf("%*s%04d  %-10s pila=[", nivel * 2, "", (int)(p - prog),
           k >= 0 ? tabla_inst[k].nombre : "???");
    for (d = stack; d < stackp; d++) {
        if (d != stack) printf(", ");
        if (d->tipo == V_STR) printf("'%s'", d->str);
        else                  printf("%s", texto(*d, buf));
    }
    printf("]\n");
}
