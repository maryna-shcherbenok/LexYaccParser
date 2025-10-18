CC=gcc
CFLAGS=-O2 -Wall -std=c11
LEX=flex
YACC=bison

all: mcparse

lexer.c: lexer.l parser.tab.h
	$(LEX) -o lexer.c lexer.l

parser.tab.c parser.tab.h: parser.y
	$(YACC) -d -v parser.y -o parser.tab.c

mcparse: parser.tab.c lexer.c ast.c symtab.c codegen_c.c main.c
	$(CC) $(CFLAGS) -o mcparse parser.tab.c lexer.c ast.c symtab.c codegen_c.c main.c

clean:
	rm -f mcparse parser.tab.c parser.tab.h lexer.c out.c ast.dot *.o program
