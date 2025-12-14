%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Vedaa_Anand_PA4_translator.h"
#include "Vedaa_Anand_PA4.tab.h"

extern int yylineno;
%}

%option yylineno
%option noyywrap
%option noinput
%option nounput

DIGIT           [0-9]
NONZERO         [1-9]
LETTER          [a-z]
UPPERCASE       [A-Z]
SIGN            [+-]

%%

"PROGRAM"       { return PROGRAM; }
"FUNCTION"      { return FUNCTION; }
"VAR"           { return VAR; }
"INTEGER"       { return INTEGER; }
"STRING"        { return STRING; }
"WHILE"         { return WHILE; }
"DO"            { return DO; }
"IF"            { return IF; }
"THEN"          { return THEN; }
"ELSE"          { return ELSE; }
"BEGIN"         { return BEGIN_KW; }
"END"           { return END; }

{LETTER}+       { 
                    yylval.str = strdup(yytext); 
                    return ID; 
                }

0               { 
                    yylval.str = strdup(yytext); 
                    return NUM; 
                }

{SIGN}?{NONZERO}{DIGIT}* { 
                    yylval.str = strdup(yytext); 
                    return NUM; 
                }

'([a-zA-Z0-9 ]*)' { 
                    yylval.str = strdup(yytext); 
                    return STR; 
                }

"*"             { return MULOP; }
"/"             { return DIVOP; }
"+"             { return ADDOP; }
"-"             { return SUBOP; }
"<"             { return LT; }
">"             { return GT; }
"<="            { return LE; }
">="            { return GE; }
"="             { return EQ; }
"<>"            { return NE; }
":="            { return ASSIGN; }
"("             { return LPAREN; }
")"             { return RPAREN; }
","             { return COMMA; }
";"             { return SEMICOLON; }
"."             { return PERIOD; }
":"             { return COLON; }

"{"[^}]*"}"     { /* Single line comment - ignore */ }

[ \t\r\n]+      { /* Whitespace - ignore */ }

.               { 
                    fprintf(stderr, "Unrecognized character: %s\n", yytext); 
                }

%%