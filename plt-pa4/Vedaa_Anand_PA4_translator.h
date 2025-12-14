#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>

/* Type definitions */
typedef enum
{
    TYPE_INTEGER,
    TYPE_STRING,
    TYPE_FUNCTION,
    TYPE_VOID
} DataType;

typedef struct
{
    char **names;
    int *lines;
    size_t count;
    size_t capacity;
} IdList;

typedef struct
{
    char **addrs;
    DataType *types;
    size_t count;
    size_t capacity;
} ArgList;

/* Symbol structure */
typedef struct symbol
{
    char *name;
    DataType type;
    int size;
    int offset;
    struct symbolTable *nestedTable;
    struct symbolTable *owner;
    struct symbol *next;
    int isTemp;
    int isParam;
    int isRetVal;
    int paramIndex;
    int paramCount;
    DataType returnType;
} symbol;

/* Symbol Table structure */
typedef struct symbolTable
{
    char *name;
    symbol *head;
    struct symbolTable *parent;
    int currentOffset;
} symbolTable;

/* Quad operation types */
typedef enum
{
    OP_ASSIGN,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_LT,
    OP_GT,
    OP_LE,
    OP_GE,
    OP_EQ,
    OP_NE,
    OP_GOTO,
    OP_IF_GOTO,
    OP_IF_FALSE_GOTO,
    OP_PARAM,
    OP_CALL,
    OP_RETURN,
    OP_LABEL,
    OP_READ,
    OP_PRINT,
    OP_STOP,
    OP_ADDR,
    OP_DEREF,
    OP_ARRAY_READ,
    OP_ARRAY_WRITE
} QuadOp;

/* Quad structure */
typedef struct quad
{
    QuadOp op;
    char *arg1;
    char *arg2;
    char *result;
    char *relop;
    int index;
} quad;

/* List structure for backpatching */
typedef struct list
{
    int index;
    struct list *next;
} list;

/* Global variables */
extern symbolTable *globalST;
extern symbolTable *currentST;
extern quad **quadArray;
extern int quadIndex;
extern int quadCapacity;
extern int tempCount;
extern FILE *asmFile;
extern int semanticErrorCount;

/* Symbol Table functions */
symbolTable *createSymbolTable(const char *name, symbolTable *parent);
symbol *lookupSymbol(symbolTable *st, const char *name);
symbol *lookupSymbolRecursive(symbolTable *st, const char *name);
symbol *insertSymbol(symbolTable *st, const char *name, DataType type, int lineNumber);
symbol *genTemp(DataType type);
void printSymbolTable(symbolTable *st, FILE *fp);
void printAllSymbolTables(symbolTable *st, FILE *fp);

/* Quad Array functions */
void initQuadArray();
void addQuad(QuadOp op, const char *arg1, const char *arg2, const char *result);
void printQuadArray(FILE *fp);
void freeQuadArray();
void setQuadRelOp(int quadIdx, const char *relop);

/* List functions for backpatching */
list *makeList(int index);
list *mergeLists(list *l1, list *l2);
void backPatch(list *l, int target);

/* Code generation functions */
void generateAssembly(const char *filename);
void generateFunctionPrologue(const char *funcName, symbolTable *funcST);
void generateFunctionEpilogue(const char *funcName);
void generateQuadAssembly(quad *q, symbolTable *funcST);
void generateDataSection();
void generateTextSection();

/* Helper functions */
char *newLabel();
int getSymbolOffset(symbolTable *st, const char *name);
symbol *getSymbol(symbolTable *st, const char *name);
int isNumber(const char *str);
int isStringLiteral(const char *str);
void reportSemanticError(int lineNumber, const char *fmt, ...);
int hasSemanticErrors();
void resetSemanticErrors();

/* Memory management */
void freeSymbolTable(symbolTable *st);
void freeSymbol(symbol *sym);

#endif /* TRANSLATOR_H */