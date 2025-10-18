%option noyywrap nodefault yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

static char* strclone(const char* s) {
    size_t n = strlen(s) + 1;
    char* p = (char*)malloc(n);
    if (!p) { perror("malloc"); exit(1); }
    memcpy(p, s, n);
    return p;
}
%}

DIGIT      [0-9]
ID_START   [a-zA-Z_]
ID_CONT    [a-zA-Z_0-9]
WS         [ \t\r]+

%%

"//".*                              { /* single-line comment */ }
"/*"([^*]|\*+[^*/])*\*+"/"         { /* multi-line comment */ }

{WS}                                { }
\n                                  { /* yylineno advances automatically */ }

"int"                               { return T_INT; }
"float"                             { return T_FLOAT; }
"bool"                              { return T_BOOL; }
"true"                              { yylval.ival = 1; return BOOL_LIT; }
"false"                             { yylval.ival = 0; return BOOL_LIT; }
"if"                                { return IF; }
"else"                              { return ELSE; }
"while"                             { return WHILE; }
"print"                             { return PRINT; }

"=="                                { return EQ; }
"!="                                { return NEQ; }
"<="                                { return LE; }
">="                                { return GE; }
"&&"                                { return AND; }
"\|\|"                              { return OR; }

"="                                 { return '='; }
"<"                                 { return '<'; }
">"                                 { return '>'; }
"!"                                 { return '!'; }
"\+"                                { return '+'; }
"-"                                 { return '-'; }
"\*"                                { return '*'; }
"/"                                 { return '/'; }
"\("                                { return '('; }
"\)"                                { return ')'; }
"\{"                                { return '{'; }
"\}"                                { return '}'; }
";"                                 { return ';'; }

{ID_START}{ID_CONT}*                { yylval.sval = strclone(yytext); return IDENT; }

{DIGIT}+"."{DIGIT}+                 { yylval.fval = atof(yytext); return FLOAT_LIT; }
{DIGIT}+                            { yylval.ival = atoi(yytext); return INT_LIT; }

.                                   { fprintf(stderr,"Lex error line %d: '%s'\n",yylineno,yytext); }

%%
