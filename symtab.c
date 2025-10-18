#include "symtab.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static char* xstrdup2(const char* s){
    if(!s) return NULL;
    size_t n=strlen(s)+1;
    char* p=(char*)malloc(n);
    if(!p){ perror("malloc"); exit(1); }
    memcpy(p,s,n);
    return p;
}

void symtab_init(SymTab* t){ t->n=0; }

int symtab_declare(SymTab* t, const char* n, TypeTag ty){
    for(int i=0;i<t->n;i++)
        if(strcmp(t->arr[i].name,n)==0)
            return 0; /* already declared */
    if(t->n>=MAXSYM) return 0;
    t->arr[t->n].name = xstrdup2(n);
    t->arr[t->n].ty   = ty;
    t->n++;
    return 1;
}
