#include "ast.h"
#include <string.h>

/* small safe helpers (portable) */
static char* xstrdup(const char* s){
    if(!s) return NULL;
    size_t n = strlen(s)+1;
    char* p = (char*)malloc(n);
    if(!p){ perror("malloc"); exit(1); }
    memcpy(p,s,n);
    return p;
}
static char* xfmt_int(int v){
    char buf[64];
    snprintf(buf,sizeof(buf),"%d",v);
    return xstrdup(buf);
}
static char* xfmt_float(double v){
    char buf[64];
    /* %g avoids trailing zeros, adequate here */
    snprintf(buf,sizeof(buf),"%g",v);
    return xstrdup(buf);
}

AST* ast_new(NodeTag tag, const char* val, int nkids){
    AST* n = (AST*)calloc(1,sizeof(AST));
    if(!n){ perror("calloc"); exit(1); }
    n->tag = tag;
    n->ty  = TY_UNKNOWN;
    n->val = val ? xstrdup(val) : NULL;
    n->nkids = nkids;
    if(nkids>0){
        n->kids = (AST**)calloc(nkids,sizeof(AST*));
        if(!n->kids){ perror("calloc"); exit(1); }
    }
    return n;
}
void ast_set_kid(AST* p,int i,AST* c){ if(p && i>=0 && i<p->nkids) p->kids[i]=c; }

AST* ast_leaf_int(int v){
    AST* n = ast_new(NT_INT,NULL,0);
    n->ty = TY_INT;
    n->val = xfmt_int(v);
    return n;
}
AST* ast_leaf_float(double v){
    AST* n = ast_new(NT_FLOAT,NULL,0);
    n->ty = TY_FLOAT;
    n->val = xfmt_float(v);
    return n;
}
AST* ast_leaf_bool(int v){
    AST* n = ast_new(NT_BOOL,NULL,0);
    n->ty = TY_BOOL;
    n->val = xstrdup(v ? "true" : "false");
    return n;
}
AST* ast_leaf_ident(const char* s){
    AST* n = ast_new(NT_IDENT,s,0);
    return n;
}

/* DOT output */
void ast_to_dot(AST* n, FILE* f, int* id){
    if(!n) return;
    int me = (*id)++;
    const char* name[] = {
        "PROGRAM","LIST","TYPE","DECL","ASSIGN","PRINT","IF","WHILE",
        "UNARY","BINARY","INT","FLOAT","BOOL","IDENT"
    };
    fprintf(f,"node%d[label=\"%s",me,name[n->tag]);
    if(n->val) fprintf(f,"\\n%s",n->val);
    fprintf(f,"\"];\n");
    for(int i=0;i<n->nkids;i++){
        int child_id = *id;
        ast_to_dot(n->kids[i],f,id);
        fprintf(f,"node%d->node%d;\n",me,child_id);
    }
}
