%option noyywrap
%{
#include <stdio.h>
%}

/* definitions */
ID       [a-z]+
NUM      (0|[+-]?[1-9][0-9]*)
STR      \'[A-Za-z0-9 ]*\'

/* rules */
%%
"PROGRAM"        { printf("KEYWORD: %s\n", yytext); }
"FUNCTION"       { printf("KEYWORD: %s\n", yytext); }
"VAR"            { printf("KEYWORD: %s\n", yytext); }
"INTEGER"        { printf("KEYWORD: %s\n", yytext); }
"STRING"         { printf("KEYWORD: %s\n", yytext); }
"WHILE"          { printf("KEYWORD: %s\n", yytext); }
"DO"             { printf("KEYWORD: %s\n", yytext); }
"IF"             { printf("KEYWORD: %s\n", yytext); }
"THEN"           { printf("KEYWORD: %s\n", yytext); }
"ELSE"           { printf("KEYWORD: %s\n", yytext); }
"BEGIN"          { printf("KEYWORD: %s\n", yytext); }
"END"            { printf("KEYWORD: %s\n", yytext); }

{ID}             { printf("IDENTIFIER: %s\n", yytext); }
{NUM}            { printf("CONSTANT: %s\n", yytext); }
{STR}            { printf("STRING LITERAL: %s\n", yytext); }

":="             { printf("PUNCTUATOR: %s\n", yytext); }
"<>"             { printf("PUNCTUATOR: %s\n", yytext); }
"<="             { printf("PUNCTUATOR: %s\n", yytext); }
">="             { printf("PUNCTUATOR: %s\n", yytext); }


[-+*/<>=:(),;\.] { printf("PUNCTUATOR: %s\n", yytext); }

\{[^\n]*\}       { /* skip */ }

[ \t\r\n]+       { /* skip */ }

.                { printf("UNRECOGNIZED CHARACTER: %s\n", yytext); }
%%
