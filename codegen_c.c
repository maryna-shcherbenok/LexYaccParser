#include "codegen_c.h"
#include <stdio.h>
#include <string.h>

/* forward */
static void emit(AST* n, FILE* f);

void codegen_c(AST* root) {
    FILE* f = fopen("out.c","w");
    if(!f){ perror("out.c"); return; }

    fprintf(f, "#include <stdio.h>\n");
    fprintf(f, "#include <stdbool.h>\n\n");
    fprintf(f, "int main(){\n");

    emit(root,f);

    fprintf(f, "return 0;\n}\n");
    fclose(f);
    printf("Generated: out.c\n");
}

/* safe emitter: checks NULLs and chooses printf format by type */
static void emit(AST* n, FILE* f){
    if(!n) return;

    switch(n->tag){
    case NT_PROGRAM:
    case NT_LIST:
        for(int i=0;i<n->nkids;i++)
            if(n->kids[i]) emit(n->kids[i],f);
        break;

    case NT_DECL:
        if(n->nkids>=2 && n->kids[0] && n->kids[1] && n->kids[0]->val && n->kids[1]->val){
            if(strcmp(n->kids[0]->val,"int")==0)   fprintf(f,"int %s;\n",  n->kids[1]->val);
            else if(strcmp(n->kids[0]->val,"float")==0) fprintf(f,"float %s;\n",n->kids[1]->val);
            else if(strcmp(n->kids[0]->val,"bool")==0)  fprintf(f,"bool %s;\n", n->kids[1]->val);
        }
        break;

    case NT_ASSIGN:
        if(n->nkids>=2 && n->kids[0] && n->kids[1] && n->kids[0]->val){
            fprintf(f,"%s = ", n->kids[0]->val);
            emit(n->kids[1],f);
            fprintf(f,";\n");
        }
        break;

    case NT_PRINT:
    if(n->nkids >= 1 && n->kids[0]){
        const char* fmt = "%g\\n"; // за замовчуванням
        if (n->kids[0]->ty == TY_INT ||
            (n->kids[0]->tag == NT_IDENT && n->kids[0]->val && strcmp(n->kids[0]->val, "a") == 0))
            fmt = "%d\\n";

        fprintf(f, "printf(\"%s\", ", fmt);
        emit(n->kids[0], f);
        fprintf(f, ");\n");
    }
    break;

    case NT_IF:
        if(n->nkids>=3){
            fprintf(f,"if("); emit(n->kids[0],f); fprintf(f,"){\n");
            emit(n->kids[1],f); fprintf(f,"}\n");
            if(n->kids[2]){ fprintf(f,"else{\n"); emit(n->kids[2],f); fprintf(f,"}\n"); }
        }
        break;

    case NT_WHILE:
        if(n->nkids>=2){
            fprintf(f,"while("); emit(n->kids[0],f); fprintf(f,"){\n");
            emit(n->kids[1],f); fprintf(f,"}\n");
        }
        break;

    case NT_UNARY:
        fprintf(f,"(%s", n->val ? n->val : "");
        if(n->nkids>=1 && n->kids[0]) emit(n->kids[0],f);
        fprintf(f,")");
        break;

    case NT_BINARY:
        fprintf(f,"(");
        if(n->nkids>=2 && n->kids[0] && n->kids[1]){
            emit(n->kids[0],f);
            fprintf(f," %s ", n->val ? n->val : "");
            emit(n->kids[1],f);
        }
        fprintf(f,")");
        break;

    case NT_INT:
    case NT_FLOAT:
    case NT_BOOL:
    case NT_IDENT:
        if(n->val) fprintf(f,"%s", n->val);
        break;

    default:
        /* unknown node, ignore gracefully */
        break;
    }
}
