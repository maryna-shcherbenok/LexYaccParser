#ifndef SYMTAB_H
#define SYMTAB_H

#include "ast.h"

#define MAXSYM 256

typedef struct {
    char* name;
    TypeTag ty;
} SymEntry;

typedef struct {
    SymEntry arr[MAXSYM];
    int n;
} SymTab;

void symtab_init(SymTab* t);
int  symtab_declare(SymTab* t, const char* n, TypeTag ty);

#endif
