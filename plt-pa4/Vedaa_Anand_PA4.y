%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Vedaa_Anand_PA4_translator.h"

extern int yylex();
extern int yylineno;
void yyerror(const char *s);

symbolTable *globalST = NULL;
symbolTable *currentST = NULL;
quad **quadArray = NULL;
int quadIndex = 0;
int quadCapacity = 1000;
int tempCount = 0;
int labelCount = 0;

char *currentFunction = NULL;
symbol *currentFunctionSymbol = NULL;
int currentParamIndex = 0;

static IdList makeIdList(void);
static void appendId(IdList *list, const char *name, int line);
static void freeIdList(IdList *list);
static void declareIdentifierList(IdList *list, DataType dtype);
static void declareParameterList(IdList *list, DataType dtype);
static ArgList makeArgList(void);
static void appendArg(ArgList *list, const char *addr, DataType type);
static void freeArgList(ArgList *list);
static symbol *findParameterByIndex(symbolTable *st, int index);
static void ensureComparable(DataType left, DataType right, const char *context, int line);
static void ensureNumeric(DataType type, const char *context, int line);
%}

%union {
    char *str;
    DataType dtype;
    IdList idlist;
    ArgList arglist;
    struct {
        char *addr;
        DataType type;
        list *truelist;
        list *falselist;
        list *nextlist;
    } expr;
    struct {
        list *nextlist;
    } stmt;
    int quad_index;
}

%token PROGRAM FUNCTION VAR INTEGER STRING WHILE DO IF THEN ELSE BEGIN_KW END
%token <str> ID NUM STR
%token MULOP DIVOP ADDOP SUBOP
%token LT GT LE GE EQ NE
%token ASSIGN LPAREN RPAREN COMMA SEMICOLON PERIOD COLON

%type <str> program_name
%type <dtype> type
%type <expr> expression simple_expression term factor
%type <stmt> statement statement_list compound_statement
%type <stmt> selection_statement iteration_statement
%type <quad_index> M N
%type <idlist> variable_list variable_list_params
%type <arglist> expression_list expression_list_opt

%left ADDOP SUBOP
%left MULOP DIVOP
%nonassoc LT GT LE GE EQ NE
%nonassoc THEN
%nonassoc ELSE

%%

program:
    PROGRAM program_name SEMICOLON {
        globalST = createSymbolTable("global", NULL);
        currentST = globalST;
    }
    declaration_list_opt function_declaration_list_opt 
    compound_statement PERIOD {
        addQuad(OP_STOP, NULL, NULL, NULL);
    }
    ;

program_name:
    ID { $$ = $1; }
    ;

declaration_list_opt:
    declaration_list
    | /* empty */
    ;

declaration_list:
    declaration_list VAR variable_list COLON type SEMICOLON {
        declareIdentifierList(&$3, $5);
        freeIdList(&$3);
    }
    | VAR variable_list COLON type SEMICOLON {
        declareIdentifierList(&$2, $4);
        freeIdList(&$2);
    }
    ;

variable_list:
    ID {
        IdList list = makeIdList();
        appendId(&list, $1, yylineno);
        $$ = list;
    }
    | variable_list COMMA ID {
        appendId(&$1, $3, yylineno);
        $$ = $1;
    }
    ;

type:
    INTEGER { $$ = TYPE_INTEGER; }
    | STRING { $$ = TYPE_STRING; }
    ;

function_declaration_list_opt:
    function_declaration_list
    | /* empty */
    ;

function_declaration_list:
    function_declaration_list function_declaration SEMICOLON
    | function_declaration SEMICOLON
    ;

function_declaration:
    function_header {
        if (currentFunctionSymbol && currentFunctionSymbol->nestedTable)
        {
            currentST = currentFunctionSymbol->nestedTable;
        }
    }
    declaration_list_opt compound_statement {
        addQuad(OP_RETURN, "retVal", NULL, NULL);
        if (currentST != NULL)
        {
            currentST = currentST->parent;
        }
        if (currentFunction) {
            free(currentFunction);
            currentFunction = NULL;
        }
        currentFunctionSymbol = NULL;
        currentParamIndex = 0;
    }
    ;

function_header:
    FUNCTION ID {
        if (currentFunction)
        {
            free(currentFunction);
        }
        currentFunction = strdup($2);
        currentFunctionSymbol = insertSymbol(currentST, $2, TYPE_FUNCTION, yylineno);
        if (currentFunctionSymbol && currentFunctionSymbol->nestedTable == NULL)
        {
            symbolTable *funcTable = createSymbolTable($2, currentST);
            currentFunctionSymbol->nestedTable = funcTable;
        }
        if (currentFunctionSymbol && currentFunctionSymbol->nestedTable)
        {
            symbol *retSym = lookupSymbol(currentFunctionSymbol->nestedTable, "retVal");
            if (retSym == NULL)
            {
                insertSymbol(currentFunctionSymbol->nestedTable, "retVal", TYPE_VOID, yylineno);
            }
        }
        currentParamIndex = 0;
        if (currentFunctionSymbol)
        {
            currentFunctionSymbol->paramCount = 0;
            currentFunctionSymbol->returnType = TYPE_VOID;
        }
    }
    LPAREN parameter_list_opt RPAREN COLON type {
        if (currentFunctionSymbol)
        {
            currentFunctionSymbol->returnType = $8;
            if (currentFunctionSymbol->nestedTable)
            {
                symbol *retSym = lookupSymbol(currentFunctionSymbol->nestedTable, "retVal");
                if (retSym)
                {
                    retSym->type = $8;
                    int newSize = (retSym->type == TYPE_STRING) ? 8 : 4;
                    if (retSym->size != newSize)
                    {
                        currentFunctionSymbol->nestedTable->currentOffset += newSize;
                        retSym->size = newSize;
                        retSym->offset = -currentFunctionSymbol->nestedTable->currentOffset;
                    }
                }
            }
        }
    } SEMICOLON
    ;

parameter_list_opt:
    parameter_list
    | /* empty */
    ;

parameter_list:
    parameter_declaration
    | parameter_list SEMICOLON parameter_declaration
    ;

parameter_declaration:
    variable_list_params COLON type {
        declareParameterList(&$1, $3);
        freeIdList(&$1);
    }
    ;

variable_list_params:
    ID {
        IdList list = makeIdList();
        appendId(&list, $1, yylineno);
        $$ = list;
    }
    | variable_list_params COMMA ID {
        appendId(&$1, $3, yylineno);
        $$ = $1;
    }
    ;

compound_statement:
    BEGIN_KW M statement_list END {
        $$.nextlist = $3.nextlist;
        if ($3.nextlist != NULL) {
            backPatch($3.nextlist, $2);
        }
    }
    ;

M:
    /* empty */ {
        $$ = quadIndex;
    }
    ;

N:
    /* empty */ {
        $$ = quadIndex;
        addQuad(OP_GOTO, NULL, NULL, NULL);
    }
    ;

statement_list:
    statement {
        $$.nextlist = $1.nextlist;
    }
    | statement_list SEMICOLON M statement {
        backPatch($1.nextlist, $3);
        $$.nextlist = $4.nextlist;
    }
    ;

statement:
    ID ASSIGN expression {
        const char *targetName = $1;
        symbol *lhsSym = lookupSymbolRecursive(currentST, $1);

        if (currentFunctionSymbol && strcmp($1, currentFunctionSymbol->name) == 0 && currentFunctionSymbol->nestedTable)
        {
            symbol *retSym = lookupSymbol(currentFunctionSymbol->nestedTable, "retVal");
            if (retSym)
            {
                lhsSym = retSym;
                targetName = retSym->name;
            }
        }

        if (lhsSym == NULL)
        {
            reportSemanticError(yylineno, "assignment to undeclared identifier '%s'", $1);
        }
        else
        {
            if (lhsSym->type == TYPE_INTEGER && $3.type != TYPE_INTEGER)
            {
                reportSemanticError(yylineno, "type mismatch assigning to integer '%s'", $1);
            }
            else if (lhsSym->type == TYPE_STRING && $3.type != TYPE_STRING)
            {
                reportSemanticError(yylineno, "type mismatch assigning to string '%s'", $1);
            }

            addQuad(OP_ASSIGN, $3.addr, NULL, targetName);
        }

        $$.nextlist = NULL;
    }
    | compound_statement {
        $$.nextlist = $1.nextlist;
    }
    | selection_statement {
        $$.nextlist = $1.nextlist;
    }
    | iteration_statement {
        $$.nextlist = $1.nextlist;
    }
    ;

selection_statement:
    IF expression M THEN statement N ELSE M statement {
        if ($2.type != TYPE_INTEGER)
        {
            reportSemanticError(yylineno, "non-integer condition in if statement");
        }
        if ($2.truelist != NULL) {
            backPatch($2.truelist, $3);
        }
        if ($2.falselist != NULL) {
            backPatch($2.falselist, $8);
        }
        list *temp = mergeLists($5.nextlist, makeList($6));
        $$.nextlist = mergeLists(temp, $9.nextlist);
    }
    | IF expression M THEN statement {
        if ($2.type != TYPE_INTEGER)
        {
            reportSemanticError(yylineno, "non-integer condition in if statement");
        }
        if ($2.truelist != NULL) {
            backPatch($2.truelist, $3);
        }
        $$.nextlist = mergeLists($2.falselist, $5.nextlist);
    }
    ;

iteration_statement:
    WHILE M expression M DO statement {
        if ($3.type != TYPE_INTEGER)
        {
            reportSemanticError(yylineno, "non-integer condition in while statement");
        }
        if ($6.nextlist != NULL) {
            backPatch($6.nextlist, $2);
        }
        if ($3.truelist != NULL) {
            backPatch($3.truelist, $4);
        }
        $$.nextlist = $3.falselist;
        addQuad(OP_GOTO, NULL, NULL, NULL);
        char buf[20];
        sprintf(buf, "%d", $2);
        if (quadIndex > 0 && quadArray[quadIndex-1] != NULL) {
            quadArray[quadIndex-1]->result = strdup(buf);
        }
    }
    ;

expression_list:
    expression {
        ArgList list = makeArgList();
        appendArg(&list, $1.addr, $1.type);
        $$ = list;
    }
    | expression_list COMMA expression {
        appendArg(&$1, $3.addr, $3.type);
        $$ = $1;
    }
    ;

expression_list_opt:
    expression_list
    | /* empty */ {
        $$ = makeArgList();
    }
    ;

expression:
    simple_expression {
        $$ = $1;
        $$.type = $1.type;
    }
    | simple_expression LT simple_expression {
        ensureComparable($1.type, $3.type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, $1.addr, $3.addr, NULL);
        setQuadRelOp(idx, "<");
        $$.truelist = makeList(idx);
        $$.falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        $$.addr = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | simple_expression GT simple_expression {
        ensureComparable($1.type, $3.type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, $1.addr, $3.addr, NULL);
        setQuadRelOp(idx, ">");
        $$.truelist = makeList(idx);
        $$.falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        $$.addr = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | simple_expression LE simple_expression {
        ensureComparable($1.type, $3.type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, $1.addr, $3.addr, NULL);
        setQuadRelOp(idx, "<=");
        $$.truelist = makeList(idx);
        $$.falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        $$.addr = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | simple_expression GE simple_expression {
        ensureComparable($1.type, $3.type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, $1.addr, $3.addr, NULL);
        setQuadRelOp(idx, ">=");
        $$.truelist = makeList(idx);
        $$.falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        $$.addr = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | simple_expression EQ simple_expression {
        ensureComparable($1.type, $3.type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, $1.addr, $3.addr, NULL);
        setQuadRelOp(idx, "=");
        $$.truelist = makeList(idx);
        $$.falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        $$.addr = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | simple_expression NE simple_expression {
        ensureComparable($1.type, $3.type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, $1.addr, $3.addr, NULL);
        setQuadRelOp(idx, "<>");
        $$.truelist = makeList(idx);
        $$.falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        $$.addr = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    ;

simple_expression:
    term {
        $$ = $1;
        $$.type = $1.type;
    }
    | simple_expression ADDOP term {
        ensureNumeric($1.type, "addition", yylineno);
        ensureNumeric($3.type, "addition", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        $$.addr = temp ? temp->name : NULL;
        addQuad(OP_ADD, $1.addr, $3.addr, $$.addr);
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | simple_expression SUBOP term {
        ensureNumeric($1.type, "subtraction", yylineno);
        ensureNumeric($3.type, "subtraction", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        $$.addr = temp ? temp->name : NULL;
        addQuad(OP_SUB, $1.addr, $3.addr, $$.addr);
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    ;

term:
    factor {
        $$ = $1;
        $$.type = $1.type;
    }
    | term MULOP factor {
        ensureNumeric($1.type, "multiplication", yylineno);
        ensureNumeric($3.type, "multiplication", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        $$.addr = temp ? temp->name : NULL;
        addQuad(OP_MUL, $1.addr, $3.addr, $$.addr);
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    | term DIVOP factor {
        ensureNumeric($1.type, "division", yylineno);
        ensureNumeric($3.type, "division", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        $$.addr = temp ? temp->name : NULL;
        addQuad(OP_DIV, $1.addr, $3.addr, $$.addr);
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
        $$.type = TYPE_INTEGER;
    }
    ;

factor:
    ID {
        symbol *sym = lookupSymbolRecursive(currentST, $1);
        if (sym == NULL)
        {
            reportSemanticError(yylineno, "undeclared identifier '%s'", $1);
            $$.addr = $1;
            $$.type = TYPE_VOID;
        }
        else
        {
            $$.addr = $1;
            $$.type = sym->type;
        }
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
    }
    | NUM {
        $$.addr = $1;
        $$.type = TYPE_INTEGER;
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
    }
    | STR {
        $$.addr = $1;
        $$.type = TYPE_STRING;
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
    }
    | LPAREN expression RPAREN {
        $$ = $2;
    }
    | ID LPAREN expression_list_opt RPAREN {
        ArgList args = $3;
        symbol *funcSym = lookupSymbolRecursive(currentST, $1);
        if (funcSym == NULL || funcSym->type != TYPE_FUNCTION)
        {
            reportSemanticError(yylineno, "call to undeclared function '%s'", $1);
            $$.addr = NULL;
            $$.type = TYPE_VOID;
        }
        else
        {
            if (funcSym->paramCount != (int)args.count)
            {
                reportSemanticError(yylineno, "function '%s' expects %d arguments but %zu provided", $1, funcSym->paramCount, args.count);
            }

            symbolTable *paramTable = funcSym->nestedTable;
            for (size_t i = 0; i < args.count; ++i)
            {
                symbol *paramSym = findParameterByIndex(paramTable, (int)i);
                if (paramSym && paramSym->type != args.types[i])
                {
                    reportSemanticError(yylineno, "argument %zu to '%s' has incompatible type", i + 1, $1);
                }
            }

            for (int i = (int)args.count - 1; i >= 0; --i)
            {
                addQuad(OP_PARAM, args.addrs[i], NULL, NULL);
            }

            symbol *temp = genTemp(funcSym->returnType);
            $$.addr = temp ? temp->name : NULL;
            $$.type = funcSym->returnType;
            addQuad(OP_CALL, $1, NULL, $$.addr);
        }
        freeArgList(&args);
        $$.truelist = NULL;
        $$.falselist = NULL;
        $$.nextlist = NULL;
    }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s at line %d\n", s, yylineno);
}

char *newLabel() {
    char *label = (char*)malloc(20);
    sprintf(label, "L%d", labelCount++);
    return label;
}

static IdList makeIdList(void)
{
    IdList list;
    list.names = NULL;
    list.lines = NULL;
    list.count = 0;
    list.capacity = 0;
    return list;
}

static void appendId(IdList *list, const char *name, int line)
{
    if (list->capacity == list->count)
    {
        size_t newCap = list->capacity == 0 ? 4 : list->capacity * 2;
        list->names = (char **)realloc(list->names, newCap * sizeof(char *));
        list->lines = (int *)realloc(list->lines, newCap * sizeof(int));
        list->capacity = newCap;
    }

    list->names[list->count] = strdup(name);
    list->lines[list->count] = line;
    list->count++;
}

static void freeIdList(IdList *list)
{
    for (size_t i = 0; i < list->count; ++i)
    {
        free(list->names[i]);
    }
    free(list->names);
    free(list->lines);
    list->names = NULL;
    list->lines = NULL;
    list->count = 0;
    list->capacity = 0;
}

static void declareIdentifierList(IdList *list, DataType dtype)
{
    for (size_t i = 0; i < list->count; ++i)
    {
        insertSymbol(currentST, list->names[i], dtype, list->lines[i]);
    }
}

static void declareParameterList(IdList *list, DataType dtype)
{
    symbolTable *paramTable = (currentFunctionSymbol && currentFunctionSymbol->nestedTable)
                                  ? currentFunctionSymbol->nestedTable
                                  : currentST;

    for (size_t i = 0; i < list->count; ++i)
    {
        symbol *paramSym = insertSymbol(paramTable, list->names[i], dtype, list->lines[i]);
        if (paramSym)
        {
            paramSym->isParam = 1;
            paramSym->paramIndex = currentParamIndex++;
            if (paramSym->owner)
            {
                paramSym->owner->currentOffset -= paramSym->size;
            }
            paramSym->offset = 16 + (paramSym->paramIndex * 8);
        }
    }

    if (currentFunctionSymbol)
    {
        currentFunctionSymbol->paramCount += (int)list->count;
    }
}

static ArgList makeArgList(void)
{
    ArgList list;
    list.addrs = NULL;
    list.types = NULL;
    list.count = 0;
    list.capacity = 0;
    return list;
}

static void appendArg(ArgList *list, const char *addr, DataType type)
{
    if (list->capacity == list->count)
    {
        size_t newCap = list->capacity == 0 ? 4 : list->capacity * 2;
        list->addrs = (char **)realloc(list->addrs, newCap * sizeof(char *));
        list->types = (DataType *)realloc(list->types, newCap * sizeof(DataType));
        list->capacity = newCap;
    }

    list->addrs[list->count] = addr ? strdup(addr) : NULL;
    list->types[list->count] = type;
    list->count++;
}

static void freeArgList(ArgList *list)
{
    for (size_t i = 0; i < list->count; ++i)
    {
        free(list->addrs[i]);
    }
    free(list->addrs);
    free(list->types);
    list->addrs = NULL;
    list->types = NULL;
    list->count = 0;
    list->capacity = 0;
}

static symbol *findParameterByIndex(symbolTable *st, int index)
{
    if (st == NULL)
    {
        return NULL;
    }

    symbol *curr = st->head;
    while (curr != NULL)
    {
        if (curr->isParam && curr->paramIndex == index)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

static void ensureNumeric(DataType type, const char *context, int line)
{
    if (type != TYPE_INTEGER)
    {
        reportSemanticError(line, "%s requires integer operands", context);
    }
}

static void ensureComparable(DataType left, DataType right, const char *context, int line)
{
    if (left != right)
    {
        reportSemanticError(line, "%s requires operands of the same type", context);
        return;
    }

    if (left != TYPE_INTEGER)
    {
        reportSemanticError(line, "%s currently supports only integer operands", context);
    }
}