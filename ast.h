#ifndef AST_H
#define AST_H

#include <stdlib.h>
#include <stdio.h>

typedef enum { TY_INT, TY_FLOAT, TY_BOOL, TY_UNKNOWN } TypeTag;

typedef enum {
    NT_PROGRAM, NT_LIST, NT_TYPE, NT_DECL,
    NT_ASSIGN, NT_PRINT, NT_IF, NT_WHILE,
    NT_UNARY, NT_BINARY,
    NT_INT, NT_FLOAT, NT_BOOL, NT_IDENT
} NodeTag;

typedef struct AST {
    NodeTag tag;
    TypeTag ty;
    char*   val;
    int     nkids;
    struct AST** kids;
} AST;

/* constructors */
AST* ast_new(NodeTag tag, const char* val, int nkids);
void ast_set_kid(AST* p, int i, AST* c);
AST* ast_leaf_int(int v);
AST* ast_leaf_float(double v);
AST* ast_leaf_bool(int v);
AST* ast_leaf_ident(const char* s);

/* dot */
void ast_to_dot(AST* n, FILE* f, int* id);

#endif
