# MiniSQL — un CRUD con yacc y máquina de pila

Intérprete de un subconjunto de SQL (crear, leer, actualizar y eliminar) construido
con la misma arquitectura que **hoc6** del curso:

> gramática (yacc) → **genera código** para una **máquina de pila** → se **ejecuta**

## 1. Archivos (y su equivalente en hoc)

| Archivo    | Equivale a        | Qué contiene |
|------------|-------------------|--------------|
| `sql.y`    | `hoc6.y`          | Gramática, acciones que generan código, `yylex` a mano, manejo de errores y `main` |
| `sql.h`    | `hoc.h`           | `Symbol`, `Datum`, `Inst`, estructuras `Tabla`/`Fila`, prototipos de instrucciones |
| `code.c`   | `code.c`          | Pila, `code()`, `execute()`, operadores y las instrucciones de cada sentencia SQL |
| `symbol.c` | `symbol.c`        | Tabla de símbolos (lista ligada): `lookup`, `install`, `emalloc` |
| `init.c`   | `init.c`          | Instala las palabras clave (`select`, `from`, …) en la tabla de símbolos |
| `Makefile` | `Makefile`        | Usa `yacc`/`byacc` del sistema o el `oyacc` de `../herramientas/yacc` |
| `ejemplo.sql` | —              | Demostración de todo el CRUD |
| `ejemplo2.sql` | —             | Demostración de `ORDER BY`, `COUNT(*)`, `SAVE` y `LOAD` |
| `salidas/`  | —              | Se crea al ejecutar: un `consultaN.tbl` por cada `SELECT` |

## 2. Compilar y ejecutar

Coloca la carpeta `minisql/` **al mismo nivel** que `herramientas/` (el Makefile busca
`../herramientas/yacc/oyacc` y lo compila solo si hace falta).

```
make                      # genera ./minisql
./minisql ejemplo.sql     # ejecuta un script
./minisql                 # modo interactivo (sentencias terminadas en ';')
./minisql -t ejemplo.sql  # con listado del código generado y traza de la pila
make clean
```

## 3. Lenguaje soportado

Las sentencias terminan en `;`. Palabras clave sin distinguir mayúsculas. Comentarios con `--`.
Textos entre comillas simples (`'it''s'`). Tipos: `INT`, `FLOAT`, `TEXT`.

```
CREATE TABLE t (col tipo, ...);
DROP TABLE t;
INSERT INTO t VALUES (v1, v2, ...);
INSERT INTO t (c1, c2) VALUES (v1, v2);        -- las demás columnas quedan en NULL
SELECT * | c1, c2 | COUNT(*) FROM t [WHERE cond] [ORDER BY col [ASC|DESC]];
UPDATE t SET c1 = expr [, c2 = expr ...] [WHERE cond];
DELETE FROM t [WHERE cond];
SHOW TABLES;    DESCRIBE t;    TRACE ON;  TRACE OFF;
SAVE 'archivo.sql';     LOAD 'archivo.sql';    -- guardar / recuperar la base
```

`SAVE` escribe la base como un **script SQL** (`CREATE TABLE` + un `INSERT` por fila) y `LOAD`
lo ejecuta con el propio intérprete, así que el respaldo es legible y editable. Si un error de
ejecución ocurre durante un `LOAD` (por ejemplo, la tabla ya existe), la carga se interrumpe.

### Resultados de las consultas: `salidas/consultaN.tbl`

Cada `SELECT` (también `COUNT(*)`) guarda su resultado en la subcarpeta `salidas/`, con un
archivo distinto por consulta: `consulta1.tbl`, `consulta2.tbl`, … La carpeta se crea sola y la
numeración continúa entre ejecuciones (si ya existe `consulta8.tbl`, la siguiente es la 9); para
empezar de nuevo basta con borrar la carpeta. Un `SELECT` con error no genera archivo.

```
================================================================
 MiniSQL - Consulta 2
 Fecha    : 2026-12-07 17:44:44
 Tabla    : alumnos
 Consulta : SELECT nombre, promedio FROM alumnos WHERE promedio >= 8 ORDER BY promedio DESC;
================================================================

+--------+----------+
| nombre | promedio |
+--------+----------+
| Ana    |      9.5 |
| Jose   |     8.75 |
+--------+----------+
(2 filas)
```

El encabezado dice el número de consulta, la fecha y hora, la tabla y el texto exacto de la
consulta; debajo va la misma tabla con bordes que se ve en pantalla. Ambas salidas las produce
una sola función, `imprimir_resultado(FILE *fp, ...)` en `code.c`, que se llama una vez con
`stdout` y otra con el archivo. El texto de la consulta lo va guardando el analizador léxico
(`lee()` / `devuelve()` en `sql.y`) y el archivo lo escribe `guardar_tbl()` al final de `selectcode`.

Expresiones (en `WHERE`, `SET` y `VALUES`): números, textos, `NULL`, columnas, `+ - * /`,
`= <> != < <= > >=`, `AND OR NOT`, `IS NULL`, `IS NOT NULL` y paréntesis.
Precedencia de menor a mayor: `OR`, `AND`, `NOT`, comparaciones, `+ -`, `* /`, `-` unario.

### Gramática (resumen)

```
list    : /* nada */ | list ';' | list stmt ';' | list error ';'
stmt    : create | drop | insert | select | update | delete | show | describe | trace
        | SAVE STRING | LOAD STRING
create  : CREATE TABLE ident '(' coldefs ')'          coldef : ident tipo
insert  : INSERT INTO ident VALUES '(' exprlist ')'
        | INSERT INTO ident '(' idlist ')' VALUES '(' exprlist ')'
select  : SELECT selcols FROM ident where_opt order_opt
selcols : '*' | COUNT '(' '*' ')' | collist
order_opt : /* nada */ | ORDER BY ident dir           dir : /* nada */ | ASC | DESC
update  : UPDATE ident SET asiglist where_opt         asig   : ident '=' expr
delete  : DELETE FROM ident where_opt
where_opt : /* nada */ | WHERE expr
expr    : NUMBER | STRING | NULO | ident | '(' expr ')' | expr op expr | '-' expr
        | NOT expr | expr IS NULO | expr IS NOT NULO
```

## 4. Cómo funciona una sentencia

```
 texto SQL ──► yylex (tokens) ──► yyparse (gramática) ──► code(): llena prog[]
                                                              │  al llegar a ';'
                                                              ▼
                                 execute(prog): la máquina de pila corre el código
```

1. `yylex` convierte el texto en tokens. Las palabras clave están en la tabla de símbolos
   (`init.c`); un nombre que no existe se instala como `UNDEF` y se devuelve como `IDENT`;
   si ya es una tabla se devuelve `TABNAME`.
2. `yyparse` reconoce **una** sentencia. Cada regla emite instrucciones con `code()`.
3. Al reducir `list stmt ';'` se emite `STOP` y se hace `return 1`; `run()` llama a `execute(prog)`.
4. Si hay error de sintaxis, la regla `list error ';'` reinicia el código y sigue con la
   siguiente sentencia. Si hay error de ejecución, `execerror` hace `longjmp` y se aborta solo
   esa sentencia (igual que en hoc).

### La tabla de símbolos es el catálogo

Cuando se ejecuta `CREATE TABLE alumnos ...`, el símbolo `alumnos` cambia de tipo
`UNDEF` a `TABNAME` y su campo `u.tabla` apunta a la tabla en memoria. `DROP TABLE` lo
regresa a `UNDEF`. Así `SHOW TABLES` solo recorre la lista de símbolos.

## 5. La máquina de pila

Cada instrucción es un apuntador a función (`Inst`), igual que en hoc. Los **operandos en línea**
(símbolos, enteros, direcciones de código) ocupan celdas de `prog[]` justo después de la
instrucción, y la propia instrucción los lee con `*pc++`.

**Operandos y operadores** (trabajan con la pila): `constpush`, `nullpush`, `namepush`,
`typepush`, `colpush` (valor de una columna de la fila actual), `add sub mul div negate`,
`gt ge lt le eq ne`, `and or not`, `isnull isnotnull`.

**Sentencias**: `create`, `drop`, `insert`, `select`, `update`, `delete`, `setcols`,
`showtables`, `describe`, `settrace`, `save`, `load`.

### Idea central: WHERE se compila a código y se ejecuta por fila

Igual que `while` en hoc reserva una cabecera con huecos (`whilecode, STOP, STOP`) y los
rellena cuando ya conoce el cuerpo, aquí `SELECT` reserva su cabecera, deja que la gramática
genere el código de la condición y después completa los huecos:

```
select:  h[0]=selectcode  h[1]=cond  h[2]=fin  h[3]=tabla  h[4]=ncols
         h[5]=columna del ORDER BY (0 si no hay)  h[6]=1 si es DESC
update:  h[0]=updatecode  h[1]=cuerpo h[2]=cond h[3]=fin   h[4]=tabla
delete:  h[0]=deletecode  h[1]=cond  h[2]=fin  h[3]=tabla
```

`selectcode` recorre las filas; para cada una fija la fila actual y llama
`execute(cond)`; el resultado (0/1) queda en la pila y decide si la fila se incluye.

### Ejemplo real  (`./minisql -t`)

`SELECT nom FROM p WHERE id > 1 AND nom = 'Luis';`

```
--- codigo generado ---
0000  namepush   nom              mete el nombre de la columna pedida
0002  select     @0007 @0019 p 1  cond en 7, fin en 19, tabla p, 1 columna
0007  colpush    id               ┐
0009  constpush  1                │
0011  gt                          │ código de la condición
0012  colpush    nom              │ (se ejecuta una vez por fila)
0014  constpush  'Luis'           │
0016  eq                          │
0017  and                         ┘
0018  STOP                        fin de la condición
0019  STOP                        fin del programa
```

La traza de la segunda fila (`Luis`) muestra la pila evolucionando:

```
colpush    pila=[]            →  gt   pila=[2, 1]   →  1
colpush    pila=[1]           →  eq   pila=[1, 'Luis', 'Luis']  →  1
and        pila=[1, 1]        →  resultado 1: la fila entra al SELECT
```

### ORDER BY, COUNT(*) y LOAD

- **ORDER BY**: `selectcode` junta las filas que pasan el `WHERE` en un arreglo y lo ordena con
  `qsort` antes de imprimir. `NULL` va primero en `ASC`; los empates conservan el orden de
  inserción (campo `Fila.seq`).
- **COUNT(*)**: la gramática pasa `ncols = -1` en la cabecera; `selectcode` cuenta las filas que
  cumplen el `WHERE` e imprime una sola celda.
- **LOAD** no ejecuta el archivo dentro de la propia instrucción: solo anota el nombre en
  `cargar_pendiente`. Cuando `execute` termina, `run()` (en `sql.y`) llama a `incluir()`, que
  cambia la entrada al archivo, vuelve a ejecutar el mismo ciclo `run()` y restaura el estado
  (archivo, línea y `jmp_buf`). Durante la carga se apagan los mensajes de estado (`silencio`).

## 6. Decisiones de diseño

- **Valores con etiqueta** (`Datum`: `V_NULL`, `V_NUM`, `V_STR`) porque, a diferencia de hoc,
  hay dos tipos de dato. Los números se guardan como `double`; `INT` valida que sea entero.
- **UPDATE y DELETE son atómicos**: dan dos pasadas (la primera solo valida/marca). Si algo
  falla a la mitad (p. ej. división entre cero), no se modifica ninguna fila.
- **UPDATE evalúa todos los lados derechos antes de asignar**, por lo que
  `SET a = b, b = a` intercambia los valores correctamente.
- **NULL**: cualquier comparación con NULL es falsa; la aritmética con NULL da NULL.
- **Errores en español** con número de línea; el análisis continúa con la sentencia siguiente.
- Identificadores en minúsculas internamente (`Alumnos` = `alumnos`).

## 7. Límites y posibles ampliaciones

No incluye: `JOIN`, `GROUP BY`, otras funciones de agregado (`SUM`, `AVG`…), expresiones en la
lista del `SELECT`, `ORDER BY` de varias columnas, `LIKE` ni llaves primarias. Los datos viven en
memoria; solo se conservan si se usa `SAVE`. `count`, `order`, `by`, `asc`, `desc`, `save` y
`load` son palabras reservadas (no sirven como nombre de tabla o columna).
Ampliaciones naturales, de menor a mayor esfuerzo: `SUM`/`AVG`/`MIN`/`MAX` (igual que `COUNT`),
`LIKE`, `ORDER BY` con varias columnas, y llaves primarias (validar duplicados en `insertcode`).
