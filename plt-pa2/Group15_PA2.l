%option noyywrap
%{
#include "Group15_PA2.tab.h"
%}

/* definitions */
ID       [a-z]+
NUM      (0|[+-]?[1-9][0-9]*)
STR      \'[A-Za-z0-9 ]*\'

/* updated rules 2 generate tokens instead of printing */
%%
"PROGRAM"        { return PROGRAM; }
"FUNCTION"       { return FUNCTION; }
"VAR"            { return VAR; }
"INTEGER"        { return INTEGER; }
"STRING"         { return STRING; }
"WHILE"          { return WHILE; }
"DO"             { return DO; }
"IF"             { return IF; }
"THEN"           { return THEN; }
"ELSE"           { return ELSE; }
"BEGIN"          { return BEGIN_KW; }
"END"            { return END; }

":="             { return ASSIGN; }
"<="             { return LE; }
">="             { return GE; }
"<>"             { return NE; }
"<"              { return LT; }
">"              { return GT; }
"="              { return EQ; }
"+"              { return PLUS; }
"-"              { return MINUS; }
"*"              { return MULT; }
"/"              { return DIV; }
"("              { return LPAREN; }
")"              { return RPAREN; }
","              { return COMMA; }
";"              { return SEMICOLON; }
"."              { return PERIOD; }
":"              { return COLON; }

{ID}             { return IDENTIFIER; }
{NUM}            { return CONSTANT; }
{STR}            { return STRING_LITERAL; }

\{[^\n]*\}       { /* skip */ }

[ \t\r\n]+       { /* skip */ }

.                { return yytext[0]; }
%%

/* lexer updated */