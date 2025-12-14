%{
/*
 * Group15_PA3.y
 * Parser Specification with Semantic Actions for nanoPascal
 * Group 15: Vedaa Anand, Riday Chatterjee, Jiyen Khullar
 *
 * ============================================================================
 * ATTRIBUTE DESIGN FOR GRAMMAR SYMBOLS
 * ============================================================================
 *
 * TERMINALS:
 *   IDENTIFIER     - sval: lexeme string
 *   CONSTANT       - ival: integer value
 *   STRING_LITERAL - sval: string value
 *
 * NON-TERMINALS:
 *   expression, simple_expression, term, factor:
 *     - loc: Symbol* pointing to the result (variable or temp)
 *
 *   statement, statement_list, compound_statement:
 *     - nextlist: List* of quads with unfilled goto targets
 *
 *   M (marker for capturing quad index):
 *     - instr: current quad index
 *
 *   N (marker for generating unconditional jumps):
 *     - nextlist: List* containing the goto quad
 *
 *   variable_list:
 *     - idlist: IdList* of identifier names
 *
 *   type:
 *     - dtype: DataType (TYPE_INT or TYPE_STR)
 *
 *   parameter_list:
 *     - params: ParamInfo* for parameters
 *
 *   expression_list:
 *     - exprlist: array of Symbol* for arguments
 *     - count: number of expressions
 *
 * INHERITED ATTRIBUTES:
 *   - Current symbol table is maintained via global currentST pointer
 *   - Type information flows from type -> variable_list during declarations
 *
 * ============================================================================
 * MARKER AUGMENTATIONS
 * ============================================================================
 *
 * M - Marker to capture the current quad index (for backpatching targets)
 *     Used before: loops (WHILE condition), IF branches
 *     Action: saves nextQuad() to allow backpatching jumps to this point
 *
 * N - Marker to generate unconditional goto (for control flow)
 *     Used after: THEN statement (to skip ELSE), loop body (to return)
 *     Action: emits goto(-1) and returns its index for later backpatching
 *
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Group15_PA3_translator.h"

int yylex(void);
void yyerror(const char *s);
extern int yylineno;
extern FILE *yyin;

/* For tracking current function name */
static char currentFuncName[256] = "";

%}

/* Structure to hold expression list for function calls */
%code requires {
    typedef struct ExprList {
        struct Symbol *args[64];
        int count;
    } ExprList;
}

/* Define YYSTYPE union for semantic values */
%union {
    int ival;           /* Integer value for constants */
    char *sval;         /* String value for identifiers and strings */
    Symbol *sym;        /* Symbol pointer for expressions */
    List *list;         /* List for backpatching */
    IdList *idlist;     /* List of identifiers */
    DataType dtype;     /* Data type */
    ParamInfo *params;  /* Parameter info */
    int instr;          /* Instruction index for markers */
    ExprList *exprlist; /* Expression list for function calls */
}

/* Token declarations with types */
%token <sval> IDENTIFIER STRING_LITERAL
%token <ival> CONSTANT
%token PROGRAM FUNCTION VAR INTEGER STRING WHILE DO IF THEN ELSE BEGIN_KW END
%token ASSIGN LE GE NE LT GT EQ
%token PLUS MINUS MULT DIV
%token LPAREN RPAREN COMMA SEMICOLON PERIOD COLON

/* Non-terminal type declarations */
%type <sym> expression simple_expression term factor
%type <list> statement statement_list compound_statement selection_statement iteration_statement
%type <list> G
%type <instr> M
%type <idlist> variable_list
%type <dtype> type
%type <params> parameter_list
%type <exprlist> expression_list

/* Precedence and associativity */
%left LT GT LE GE NE EQ
%left PLUS MINUS
%left MULT DIV

/* Dangling else resolution: ELSE binds to nearest IF */
%nonassoc THEN
%nonassoc ELSE

%%

/* 
 * Program structure
 * PROGRAM id ; declarations functions compound_statement .
 */
program:
    PROGRAM IDENTIFIER SEMICOLON 
    {
        /* Initialize translator and global symbol table */
        initTranslator();
    }
    declaration_list_opt 
    function_declaration_list_opt 
    compound_statement PERIOD
    {
        /* Backpatch any remaining nextlist */
        backpatch($7, getNextQuad());
        /* Emit stop instruction */
        emitStop();
        free($2);
    }
    ;

/* Optional declaration list */
declaration_list_opt:
    declaration_list
    | /* empty */
    ;

/* 
 * Declaration list
 * Handles multiple VAR declarations
 */
declaration_list:
    declaration_list VAR variable_list COLON type SEMICOLON
    {
        /* Insert all variables from the list into symbol table */
        IdList *ids = $3;
        DataType t = $5;
        ScopeType scope = (currentST == globalST) ? SCOPE_GLOBAL : SCOPE_LOCAL;
        
        for (int i = 0; i < ids->count; i++) {
            insertSymbol(ids->names[i], t, scope);
        }
        free(ids);
    }
    | VAR variable_list COLON type SEMICOLON
    {
        IdList *ids = $2;
        DataType t = $4;
        ScopeType scope = (currentST == globalST) ? SCOPE_GLOBAL : SCOPE_LOCAL;
        
        for (int i = 0; i < ids->count; i++) {
            insertSymbol(ids->names[i], t, scope);
        }
        free(ids);
    }
    ;

/* 
 * Variable list
 * Collects identifier names for batch declaration
 */
variable_list:
    IDENTIFIER
    {
        $$ = createIdList($1);
        free($1);
    }
    | variable_list COMMA IDENTIFIER
    {
        $$ = appendIdList($1, $3);
        free($3);
    }
    ;

/* Type specification */
type:
    INTEGER
    {
        $$ = TYPE_INT;
    }
    | STRING
    {
        $$ = TYPE_STR;
    }
    ;

/* Optional function declaration list */
function_declaration_list_opt:
    function_declaration_list
    | /* empty */
    ;

/* Function declaration list */
function_declaration_list:
    function_declaration_list function_declaration SEMICOLON
    | function_declaration SEMICOLON
    ;

/* 
 * Function declaration
 * Handles function header, local declarations, and body
 */
function_declaration:
    function_header declaration_list_opt compound_statement
    {
        /* Backpatch compound statement's nextlist */
        backpatch($3, getNextQuad());
        
        /* Emit function end marker */
        emitFuncEnd(currentFuncName);
        
        /* Return to parent symbol table */
        currentST = currentST->parent;
    }
    ;

/* 
 * Function header
 * Creates nested symbol table for function
 */
function_header:
    FUNCTION IDENTIFIER LPAREN parameter_list RPAREN COLON type SEMICOLON
    {
        /* Insert function into current (global) symbol table */
        Symbol *funcSym = insertSymbol($2, TYPE_FUNC, SCOPE_FUNC);
        funcSym->returnType = $7;
        
        /* Create nested symbol table for function */
        SymbolTable *funcST = createSymbolTable($2, currentST);
        funcSym->nestedTable = funcST;
        
        /* Save function name */
        strncpy(currentFuncName, $2, 255);
        
        /* Switch to function's symbol table */
        currentST = funcST;
        
        /* Insert parameters into function's symbol table */
        ParamInfo *params = $4;
        if (params) {
            funcSym->paramCount = params->count;
            for (int i = 0; i < params->count; i++) {
                insertSymbol(params->names[i], params->types[i], SCOPE_PARAM);
                funcSym->paramTypes[i] = params->types[i];
            }
            free(params);
        }
        
        /* Insert return value variable (function name as return holder) */
        insertSymbol($2, $7, SCOPE_LOCAL);
        
        /* Emit function start marker */
        emitFuncStart($2);
        
        free($2);
    }
    ;

/* 
 * Parameter list
 * Collects parameter names and types
 */
parameter_list:
    variable_list COLON type
    {
        $$ = createParamInfo($1, $3);
        free($1);
    }
    | parameter_list SEMICOLON variable_list COLON type
    {
        ParamInfo *p2 = createParamInfo($3, $5);
        $$ = mergeParamInfo($1, p2);
        free($3);
        free(p2);
    }
    ;

/* 
 * Compound statement
 * BEGIN statement_list END
 */
compound_statement:
    BEGIN_KW statement_list END
    {
        $$ = $2;
    }
    ;

/* 
 * Statement list
 * Multiple statements separated by semicolons
 */
statement_list:
    statement
    {
        $$ = $1;
    }
    | statement_list SEMICOLON M statement
    {
        /* Backpatch statement_list.nextlist to M.instr */
        backpatch($1, $3);
        $$ = $4;
    }
    ;

/* 
 * Statement
 * Assignment, compound, selection, or iteration
 */
statement:
    IDENTIFIER ASSIGN expression
    {
        /* Look up or create the variable */
        Symbol *var = lookupSymbol($1);
        if (!var) {
            /* Variable not declared - insert it (shouldn't happen with correct input) */
            var = insertSymbol($1, TYPE_INT, 
                currentST == globalST ? SCOPE_GLOBAL : SCOPE_LOCAL);
        }
        
        /* Emit copy instruction: var = expression.loc */
        emitCopy(makeSymAddr(var), makeSymAddr($3));
        
        $$ = NULL;
        free($1);
    }
    | compound_statement
    {
        $$ = $1;
    }
    | selection_statement
    {
        $$ = $1;
    }
    | iteration_statement
    {
        $$ = $1;
    }
    ;

/*
 * Selection statement (IF-THEN-ELSE)
 * 
 * Structure for IF-THEN-ELSE:
 *   <expression code> -> result in temp
 *   G: ifFalse temp goto _ (backpatch to L_else)
 *   <THEN statement code>
 *   goto _ (backpatch to L_end) - emitted inline
 *   L_else: <ELSE statement code>
 *   L_end:
 * 
 * Structure for IF-THEN:
 *   <expression code> -> result in temp
 *   G: ifFalse temp goto _ (backpatch to L_end)
 *   <THEN statement code>
 *   L_end:
 */
selection_statement:
    IF expression G THEN statement ELSE
    {
        /* Mid-rule action: emit goto to skip ELSE, capture its index */
        $<instr>$ = getNextQuad();
        emitGoto(-1);
        
        /* Backpatch G (ifFalse) to start of ELSE (next quad) */
        backpatch($3, getNextQuad());
    }
    statement
    {
        /* Backpatch the goto (from mid-rule) to skip ELSE */
        quadArray[$<instr>7].target = getNextQuad();
        
        /* Merge nextlists from both branches */
        $$ = merge($5, $8);
    }
    | IF expression G THEN statement %prec THEN
    {
        /* Backpatch G (ifFalse) to after THEN statement */
        backpatch($3, getNextQuad());
        $$ = $5;
    }
    ;

/*
 * G marker
 * Emits ifFalse on the previous expression result
 * Returns a list containing the quad index for backpatching
 * 
 * This must access the expression's result ($0 refers to the previous symbol)
 * In Bison, we use %% to access $-n or we pass it explicitly.
 * A cleaner approach: we use a global to temporarily store the expression result.
 */
G:
    /* empty */
    {
        /* We need the expression result - it's $0 in this context */
        /* But we can't easily access it. Let's use a different approach. */
        /* Instead, we'll use an explicit type for the expression. */
        
        /* For now, emit a placeholder - the expression already computed a boolean */
        /* The expression value is in $<sym>0 (expression.loc) */
        int jumpQuad = getNextQuad();
        
        /* Emit ifFalse expr.loc goto _ */
        Quad *q = &quadArray[jumpQuad];
        q->op = OP_IF_FALSE;
        q->arg1 = makeSymAddr($<sym>0);  /* Access expression's loc via $<sym>0 */
        q->arg2 = makeEmptyAddr();
        q->result = makeEmptyAddr();
        q->hasArg2 = false;
        q->target = -1;  /* To be backpatched */
        quadIndex++;
        
        $$ = makeList(jumpQuad);
    }
    ;

/*
 * Iteration statement (WHILE-DO)
 *
 * Structure:
 *   M1: <expression code> -> result in temp
 *   G: ifFalse temp goto L_end (backpatch after loop)
 *   <statement code>
 *   goto M1
 *   L_end:
 */
iteration_statement:
    M WHILE expression G DO statement
    {
        /*
         * $1 = M = quad index at start of loop (before expression)
         * $4 = G = list containing ifFalse quad index
         * $6 = statement nextlist
         */
        
        /* Emit goto back to loop start */
        emitGoto($1);
        
        /* Backpatch G (ifFalse) to exit loop (current quad) */
        backpatch($4, getNextQuad());
        
        /* Backpatch statement.nextlist to loop start */
        backpatch($6, $1);
        
        $$ = NULL;
    }
    ;

/*
 * Marker M
 * Captures the current quad index for backpatching
 * This is a "marker" non-terminal with no tokens
 */
M:
    /* empty */
    {
        $$ = getNextQuad();
    }
    ;

/*
 * Expression
 * Handles relational operators
 */
expression:
    simple_expression
    {
        $$ = $1;
    }
    | simple_expression LT simple_expression
    {
        Symbol *temp = genTemp(TYPE_INT);
        /* Emit conditional: if arg1 < arg2 goto true_target */
        emitCondJump(OP_IF_LT, makeSymAddr($1), makeSymAddr($3), getNextQuad() + 3);
        emitCopy(makeSymAddr(temp), makeIntAddr(0));
        emitGoto(getNextQuad() + 2);
        emitCopy(makeSymAddr(temp), makeIntAddr(1));
        $$ = temp;
    }
    | simple_expression GT simple_expression
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitCondJump(OP_IF_GT, makeSymAddr($1), makeSymAddr($3), getNextQuad() + 3);
        emitCopy(makeSymAddr(temp), makeIntAddr(0));
        emitGoto(getNextQuad() + 2);
        emitCopy(makeSymAddr(temp), makeIntAddr(1));
        $$ = temp;
    }
    | simple_expression LE simple_expression
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitCondJump(OP_IF_LE, makeSymAddr($1), makeSymAddr($3), getNextQuad() + 3);
        emitCopy(makeSymAddr(temp), makeIntAddr(0));
        emitGoto(getNextQuad() + 2);
        emitCopy(makeSymAddr(temp), makeIntAddr(1));
        $$ = temp;
    }
    | simple_expression GE simple_expression
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitCondJump(OP_IF_GE, makeSymAddr($1), makeSymAddr($3), getNextQuad() + 3);
        emitCopy(makeSymAddr(temp), makeIntAddr(0));
        emitGoto(getNextQuad() + 2);
        emitCopy(makeSymAddr(temp), makeIntAddr(1));
        $$ = temp;
    }
    | simple_expression EQ simple_expression
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitCondJump(OP_IF_EQ, makeSymAddr($1), makeSymAddr($3), getNextQuad() + 3);
        emitCopy(makeSymAddr(temp), makeIntAddr(0));
        emitGoto(getNextQuad() + 2);
        emitCopy(makeSymAddr(temp), makeIntAddr(1));
        $$ = temp;
    }
    | simple_expression NE simple_expression
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitCondJump(OP_IF_NE, makeSymAddr($1), makeSymAddr($3), getNextQuad() + 3);
        emitCopy(makeSymAddr(temp), makeIntAddr(0));
        emitGoto(getNextQuad() + 2);
        emitCopy(makeSymAddr(temp), makeIntAddr(1));
        $$ = temp;
    }
    ;

/*
 * Simple expression
 * Handles addition and subtraction
 */
simple_expression:
    term
    {
        $$ = $1;
    }
    | simple_expression PLUS term
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitBinary(OP_PLUS, makeSymAddr(temp), makeSymAddr($1), makeSymAddr($3));
        $$ = temp;
    }
    | simple_expression MINUS term
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitBinary(OP_MINUS, makeSymAddr(temp), makeSymAddr($1), makeSymAddr($3));
        $$ = temp;
    }
    ;

/*
 * Term
 * Handles multiplication and division
 */
term:
    factor
    {
        $$ = $1;
    }
    | term MULT factor
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitBinary(OP_MULT, makeSymAddr(temp), makeSymAddr($1), makeSymAddr($3));
        $$ = temp;
    }
    | term DIV factor
    {
        Symbol *temp = genTemp(TYPE_INT);
        emitBinary(OP_DIV, makeSymAddr(temp), makeSymAddr($1), makeSymAddr($3));
        $$ = temp;
    }
    ;

/*
 * Factor
 * Handles identifiers, constants, parenthesized expressions, and function calls
 */
factor:
    IDENTIFIER
    {
        Symbol *sym = lookupSymbol($1);
        if (!sym) {
            /* Create a temporary for undeclared identifier */
            sym = insertSymbol($1, TYPE_INT, 
                currentST == globalST ? SCOPE_GLOBAL : SCOPE_LOCAL);
        }
        $$ = sym;
        free($1);
    }
    | CONSTANT
    {
        /* Create a temporary for the constant */
        Symbol *temp = genTemp(TYPE_INT);
        emitCopy(makeSymAddr(temp), makeIntAddr($1));
        $$ = temp;
    }
    | STRING_LITERAL
    {
        /* Create a temporary for the string */
        Symbol *temp = genTemp(TYPE_STR);
        emitCopy(makeSymAddr(temp), makeStrAddr($1));
        $$ = temp;
        free($1);
    }
    | LPAREN expression RPAREN
    {
        $$ = $2;
    }
    | IDENTIFIER LPAREN expression_list RPAREN
    {
        /* Function call */
        ExprList *args = $3;
        
        /* Emit param instructions for each argument */
        for (int i = 0; i < args->count; i++) {
            emitParam(makeSymAddr(args->args[i]));
        }
        
        /* Look up function */
        Symbol *func = lookupSymbol($1);
        
        /* Create temp for return value */
        Symbol *temp = genTemp(TYPE_INT);
        
        /* Emit call instruction */
        if (func) {
            emitCall(makeSymAddr(temp), makeSymAddr(func), args->count);
        } else {
            /* Function not found - create a placeholder */
            Symbol *funcSym = insertSymbol($1, TYPE_FUNC, SCOPE_FUNC);
            emitCall(makeSymAddr(temp), makeSymAddr(funcSym), args->count);
        }
        
        $$ = temp;
        free($1);
        free(args);
    }
    ;

/*
 * Expression list
 * For function call arguments
 */
expression_list:
    expression
    {
        $$ = (ExprList *)malloc(sizeof(ExprList));
        $$->args[0] = $1;
        $$->count = 1;
    }
    | expression_list COMMA expression
    {
        $1->args[$1->count++] = $3;
        $$ = $1;
    }
    ;

%%

/*
 * Error handler
 */
void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}

/*
 * Main function
 */
int main(int argc, char **argv) {
    const char *inputFile = "Group15_PA3.np";
    const char *outputFile = "Group15_PA3_quads.out";
    
    if (argc > 1) {
        inputFile = argv[1];
    }
    if (argc > 2) {
        outputFile = argv[2];
    }
    
    yyin = fopen(inputFile, "r");
    if (!yyin) {
        fprintf(stderr, "Error: Cannot open input file %s\n", inputFile);
        return 1;
    }
    
    /* Parse the input */
    if (yyparse() == 0) {
        fprintf(stderr, "Translation completed successfully.\n");

        /* Generate output file */
        generateOutput(outputFile);
        fprintf(stderr, "Output written to %s\n", outputFile);
    } else {
        fprintf(stderr, "Translation failed.\n");
    }

    
    fclose(yyin);
    return 0;
}
