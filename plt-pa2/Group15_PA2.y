%{
#include <stdio.h>
int yylex(void);
void yyerror(const char *s);
%}

%token PROGRAM FUNCTION VAR INTEGER STRING WHILE DO IF THEN ELSE BEGIN_KW END
%token ASSIGN LE GE NE LT GT EQ
%token PLUS MINUS MULT DIV
%token IDENTIFIER CONSTANT STRING_LITERAL
%token LPAREN RPAREN COMMA SEMICOLON PERIOD COLON

%left LT GT LE GE NE EQ
%left PLUS MINUS
%left MULT DIV

%%
program:
    PROGRAM IDENTIFIER SEMICOLON declaration_list_opt function_declaration_list_opt compound_statement PERIOD
    ;

/* optional declaration list */
declaration_list_opt:
    declaration_list
    | /* empty */
    ;

declaration_list:
    declaration_list VAR variable_list COLON type SEMICOLON
    | VAR variable_list COLON type SEMICOLON
    ;

variable_list:
    IDENTIFIER
    | variable_list COMMA IDENTIFIER
    ;

type:
    INTEGER
    | STRING
    ;

/* optional function declaration list */
function_declaration_list_opt:
    function_declaration_list
    | /* empty */
    ;

function_declaration_list:
    function_declaration_list function_declaration SEMICOLON
    | function_declaration SEMICOLON
    ;

function_declaration:
    function_header declaration_list_opt compound_statement
    ;

function_header:
    FUNCTION IDENTIFIER LPAREN parameter_list RPAREN COLON type SEMICOLON
    ;

parameter_list:
    variable_list COLON type
    | parameter_list SEMICOLON variable_list COLON type
    ;

compound_statement:
    BEGIN_KW statement_list END
    ;

statement_list:
    statement
    | statement_list SEMICOLON statement
    ;

statement:
    IDENTIFIER ASSIGN expression
    | compound_statement
    | selection_statement
    | iteration_statement
    ;

selection_statement:
    IF expression THEN statement
    | IF expression THEN statement ELSE statement
    ;

iteration_statement:
    WHILE expression DO statement
    ;

expression:
    simple_expression
    | simple_expression LT simple_expression
    | simple_expression GT simple_expression
    | simple_expression LE simple_expression
    | simple_expression GE simple_expression
    | simple_expression EQ simple_expression
    | simple_expression NE simple_expression
    ;

simple_expression:
    term
    | simple_expression PLUS term
    | simple_expression MINUS term
    ;

term:
    factor
    | term MULT factor
    | term DIV factor
    ;

factor:
    IDENTIFIER
    | CONSTANT
    | STRING_LITERAL
    | LPAREN expression RPAREN
    | IDENTIFIER LPAREN expression_list RPAREN
    ;

expression_list:
    expression
    | expression_list COMMA expression
    ;

%%

void yyerror(const char *s) {
    printf("%s\n", s);
}