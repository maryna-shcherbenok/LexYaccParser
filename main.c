#include <stdio.h>
#include "parser.tab.h"
#include "ast.h"
#include "codegen_c.h"
#include "symtab.h"

extern AST*   ROOT;
extern SymTab SYMS;
int yyparse(void);

int main(int argc, char** argv){
    symtab_init(&SYMS);

    if(argc < 2){
        printf("Usage: %s <source.mc>\n", argv[0]);
        return 1;
    }
    FILE* f = fopen(argv[1],"r");
    if(!f){ perror(argv[1]); return 1; }

    extern FILE* yyin; yyin = f;

    if(yyparse() == 0){
        printf("Parse OK\n");
        /* dump AST to DOT */
        FILE* dot = fopen("ast.dot","w");
        if(dot){
            fprintf(dot,"digraph AST{\n");
            int id=0;
            ast_to_dot(ROOT, dot, &id);
            fprintf(dot,"}\n");
            fclose(dot);
        }
        /* codegen */
        codegen_c(ROOT);
    } else {
        printf("Parse failed\n");
    }

    fclose(f);
    return 0;
}
