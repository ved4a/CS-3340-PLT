%option noyywrap
%{
/*
 * Group15_PA3.l
 * Lexer Specification for nanoPascal
 * Group 15: Vedaa Anand, Riday Chatterjee, Jiyen Khullar
 *
 * Updated from PA2 to support semantic values (yylval) for:
 * - IDENTIFIER: stores lexeme string
 * - CONSTANT: stores integer value and string representation
 * - STRING_LITERAL: stores string value
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Group15_PA3_translator.h"
#include "Group15_PA3.tab.h"

extern int yylineno;
%}

%option yylineno

/* Definitions */
LETTER      [a-zA-Z]
DIGIT       [0-9]
ID          [a-z][a-z0-9]*
NUM         (0|[+-]?[1-9][0-9]*)
STR         \'[^']*\'
WHITESPACE  [ \t\r\n]+

%%

    /* Keywords - must be uppercase */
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

    /* Operators */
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

    /* Delimiters */
"("              { return LPAREN; }
")"              { return RPAREN; }
","              { return COMMA; }
";"              { return SEMICOLON; }
"."              { return PERIOD; }
":"              { return COLON; }

    /* Identifiers - store the lexeme */
{ID}             { 
                    yylval.sval = strdup(yytext);
                    return IDENTIFIER; 
                 }

    /* Integer constants - store the value */
{NUM}            { 
                    yylval.ival = atoi(yytext);
                    return CONSTANT; 
                 }

    /* String literals - store the string (without quotes) */
{STR}            { 
                    /* Remove surrounding quotes */
                    int len = strlen(yytext);
                    yylval.sval = (char *)malloc(len - 1);
                    strncpy(yylval.sval, yytext + 1, len - 2);
                    yylval.sval[len - 2] = '\0';
                    return STRING_LITERAL; 
                 }

    /* Block comments: { ... } */
\{[^}]*\}        { /* Skip block comments */ }

    /* Whitespace */
{WHITESPACE}     { /* Skip whitespace */ }

    /* Unknown character */
.                { 
                    fprintf(stderr, "Warning: Unknown character '%c' at line %d\n", yytext[0], yylineno);
                    return yytext[0]; 
                 }

%%
