# make        -> compila ./minisql        make clean -> limpia
# make test   -> corre ejemplo.sql
#
# Usa yacc/byacc del sistema; si no hay, usa el oyacc de ../herramientas/yacc
# (se compila solo la primera vez).
OYACC    = ../herramientas/yacc/oyacc
YACC_CMD ?= $(shell command -v yacc 2>/dev/null || command -v byacc 2>/dev/null || echo $(OYACC))

SRC = y.tab.c symbol.c code.c init.c

minisql: $(SRC) sql.h
	gcc -o minisql $(SRC) -lm

y.tab.c y.tab.h: sql.y
	@if [ "$(YACC_CMD)" = "$(OYACC)" ] && [ ! -x "$(OYACC)" ]; then \
	    echo "Compilando oyacc..."; $(MAKE) -C ../herramientas/yacc; fi
	$(YACC_CMD) -d sql.y

test: minisql
	./minisql ejemplo.sql

clean:
	rm -f minisql y.tab.c y.tab.h *.o
.PHONY: clean test
