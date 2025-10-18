%define api.prefix {yy}
%define parse.error verbose
%locations

/* make AST/SymTab visible in parser.tab.h so %union can use AST* */
%code requires {
    #include "ast.h"
    #include "symtab.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"

extern int yylex(void);
extern int yylineno;
void yyerror(const char* s);

AST* ROOT = NULL;
SymTab SYMS;

static AST* list_append(AST* list, AST* item) {
    if (!list) return item;
    AST* out = ast_new(NT_LIST, NULL, list->nkids + 1);
    for (int i = 0; i < list->nkids; ++i) ast_set_kid(out, i, list->kids[i]);
    ast_set_kid(out, list->nkids, item);
    return out;
}
%}

/* ===== semantic value types ===== */
%union {
    int    ival;
    double fval;
    char*  sval;
    AST*   node;
}

/* tokens with payloads */
%token <sval> IDENT
%token <ival> INT_LIT BOOL_LIT
%token <fval> FLOAT_LIT

%token T_INT T_FLOAT T_BOOL IF ELSE WHILE PRINT
%token EQ NEQ LE GE AND OR

/* precedences */
%left OR
%left AND
%left EQ NEQ
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right '!' UMINUS

/* nonterminals' value type */
%type <node> program top_list top_item decl type stmt stmt_list block opt_else expr

%%

program
    : top_list                { ROOT = ast_new(NT_PROGRAM, NULL, 1); ast_set_kid(ROOT,0,$1); }
    ;

top_list
    : /* empty */             { $$ = ast_new(NT_LIST, NULL, 0); }
    | top_list top_item       { $$ = list_append($1,$2); }
    ;

top_item
    : decl ';'                { $$ = $1; }
    | stmt                    { $$ = $1; }
    ;

decl
    : type IDENT
      {
        symtab_declare(&SYMS, $2, $1->ty);
        AST* id = ast_leaf_ident($2);
        AST* d  = ast_new(NT_DECL, NULL, 2);
        ast_set_kid(d,0,$1);
        ast_set_kid(d,1,id);
        $$ = d;
      }
    ;

type
    : T_INT                   { $$=ast_new(NT_TYPE,"int",0);   $$->ty=TY_INT; }
    | T_FLOAT                 { $$=ast_new(NT_TYPE,"float",0); $$->ty=TY_FLOAT; }
    | T_BOOL                  { $$=ast_new(NT_TYPE,"bool",0);  $$->ty=TY_BOOL; }
    ;

stmt
    : IDENT '=' expr ';'
      {
        AST* id = ast_leaf_ident($1);
        AST* as = ast_new(NT_ASSIGN, "=", 2);
        ast_set_kid(as,0,id); ast_set_kid(as,1,$3);
        $$ = as;
      }
    | PRINT '(' expr ')' ';'
      {
        AST* pr = ast_new(NT_PRINT,"print",1);
        ast_set_kid(pr,0,$3); $$ = pr;
      }
    | IF '(' expr ')' stmt opt_else
      {
        AST* n = ast_new(NT_IF,"if",3);
        ast_set_kid(n,0,$3);
        ast_set_kid(n,1,$5);
        ast_set_kid(n,2,$6); /* may be NULL */
        $$ = n;
      }
    | WHILE '(' expr ')' stmt
      {
        AST* n = ast_new(NT_WHILE,"while",2);
        ast_set_kid(n,0,$3); ast_set_kid(n,1,$5);
        $$ = n;
      }
    | block                   { $$ = $1; }
    ;

opt_else
    : /* empty */             { $$ = NULL; }
    | ELSE stmt               { $$ = $2; }
    ;

block
    : '{' stmt_list '}'       { $$ = $2; }
    ;

stmt_list
    : /* empty */             { $$ = ast_new(NT_LIST,NULL,0); }
    | stmt_list stmt          { $$ = list_append($1,$2); }
    ;

expr
    : INT_LIT                 { $$=ast_leaf_int($1); }
    | FLOAT_LIT               { $$=ast_leaf_float($1); }
    | BOOL_LIT                { $$=ast_leaf_bool($1); }
    | IDENT                   { $$=ast_leaf_ident($1); }
    | '(' expr ')'            { $$=$2; }
    | '!' expr                { $$=ast_new(NT_UNARY,"!",1); ast_set_kid($$,0,$2); }
    | '-' expr %prec UMINUS   { $$=ast_new(NT_UNARY,"-",1); ast_set_kid($$,0,$2); }
    | expr '+' expr           { $$=ast_new(NT_BINARY,"+",2);  ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr '-' expr           { $$=ast_new(NT_BINARY,"-",2);  ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr '*' expr           { $$=ast_new(NT_BINARY,"*",2);  ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr '/' expr           { $$=ast_new(NT_BINARY,"/",2);  ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr '<' expr           { $$=ast_new(NT_BINARY,"<",2);  ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr '>' expr           { $$=ast_new(NT_BINARY,">",2);  ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr LE expr            { $$=ast_new(NT_BINARY,"<=",2); ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr GE expr            { $$=ast_new(NT_BINARY,">=",2); ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr EQ expr            { $$=ast_new(NT_BINARY,"==",2); ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr NEQ expr           { $$=ast_new(NT_BINARY,"!=",2); ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr AND expr           { $$=ast_new(NT_BINARY,"&&",2); ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    | expr OR expr            { $$=ast_new(NT_BINARY,"||",2); ast_set_kid($$,0,$1); ast_set_kid($$,1,$3); }
    ;

%%

void yyerror(const char* s){
    fprintf(stderr,"Parse error at line %d: %s\n", yylineno, s);
}
