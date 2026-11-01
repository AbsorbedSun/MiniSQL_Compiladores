/* symbol.c  --  Tabla de simbolos (lista ligada), igual que en hoc.
 *
 * Aqui viven: las palabras clave, los nombres de tablas/columnas y
 * (en el campo u.tabla) las tablas creadas: la tabla de simbolos
 * hace el papel de CATALOGO de la base de datos.                      */
#include "sql.h"
#include "y.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Symbol *symlist = 0;                   /* lista ligada de simbolos      */

Symbol *lookup(char *s)                /* buscar s en la tabla          */
{
    Symbol *sp;
    for (sp = symlist; sp != (Symbol *)0; sp = sp->next)
        if (strcmp(sp->name, s) == 0)
            return sp;
    return 0;                          /* 0 ==> no encontrado           */
}

Symbol *install(char *s, int t)        /* agregar s a la tabla          */
{
    Symbol *sp = (Symbol *)emalloc(sizeof(Symbol));
    sp->name = (char *)emalloc(strlen(s) + 1);
    strcpy(sp->name, s);
    sp->type = t;
    sp->u.num = 0;
    sp->next = symlist;                /* se inserta al inicio          */
    symlist = sp;
    return sp;
}

/* Constantes (numeros y cadenas del programa): se crean como simbolos
 * pero NO se ligan a la lista, para no hacer lenta la busqueda.       */
Symbol *instalar_cte(int t)
{
    Symbol *sp = (Symbol *)emalloc(sizeof(Symbol));
    sp->name = "";
    sp->type = t;
    sp->u.num = 0;
    sp->next = 0;
    return sp;
}

void *emalloc(unsigned n)              /* malloc con verificacion       */
{
    void *p = calloc(1, n);
    if (p == 0)
        execerror("sin memoria", (char *)0);
    return p;
}
