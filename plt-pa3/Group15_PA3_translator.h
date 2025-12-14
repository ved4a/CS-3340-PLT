/*
 * Group15_PA3_translator.h
 * Header file for nanoPascal to 3-Address Code Translator
 * Group 15: Vedaa Anand, Riday Chatterjee, Jiyen Khullar
 *
 * ============================================================================
 * ATTRIBUTE DESIGN FOR GRAMMAR SYMBOLS
 * ============================================================================
 *
 * TERMINALS:
 *   IDENTIFIER  - sval: lexeme string
 *   CONSTANT    - ival: integer value, sval: string representation
 *   STRING_LITERAL - sval: string value
 *
 * NON-TERMINALS:
 *   expression, simple_expression, term, factor:
 *     - loc: symbol* pointing to the result (variable or temp)
 *     - truelist: list of quads to backpatch when condition is true
 *     - falselist: list of quads to backpatch when condition is false
 *
 *   statement, statement_list, compound_statement:
 *     - nextlist: list of quads with unfilled goto targets
 *
 *   M (marker for capturing quad index):
 *     - instr: current quad index (inherited attribute simulation)
 *
 *   N (marker for generating unconditional jumps):
 *     - nextlist: list containing the goto quad
 *
 *   variable_list:
 *     - idlist: list of identifier names for declaration
 *     - count: number of identifiers
 *
 *   type:
 *     - type: data type (TYPE_INT or TYPE_STR)
 *
 *   parameter_list:
 *     - paramlist: list of parameters with their types
 *
 * INHERITED ATTRIBUTES:
 *   - Current symbol table (maintained via global currentST pointer)
 *   - Type information flows from type -> variable_list during declarations
 *
 * ============================================================================
 */

#ifndef GROUP15_PA3_TRANSLATOR_H
#define GROUP15_PA3_TRANSLATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ============================================================================
 * CONSTANTS FOR MACHINE-INDEPENDENT SIZES
 * These can be changed during machine-dependent targeting
 * ============================================================================
 */
#define SIZE_OF_INT 4
#define SIZE_OF_STR 4

#define MAX_SYMBOLS 1024
#define MAX_QUADS 4096
#define MAX_PARAMS 64
#define MAX_ID_LEN 256
#define MAX_LIST_SIZE 1024

/* ============================================================================
 * TYPE DEFINITIONS
 * ============================================================================
 */

/* Data types supported in nanoPascal */
typedef enum
{
    TYPE_INT,
    TYPE_STR,
    TYPE_VOID,
    TYPE_FUNC
} DataType;

/* Scope types */
typedef enum
{
    SCOPE_GLOBAL,
    SCOPE_LOCAL,
    SCOPE_PARAM,
    SCOPE_FUNC
} ScopeType;

/* Opcode types for 3-address code */
typedef enum
{
    OP_PLUS,       /* x = y + z */
    OP_MINUS,      /* x = y - z */
    OP_MULT,       /* x = y * z */
    OP_DIV,        /* x = y / z */
    OP_UMINUS,     /* x = -y (unary minus) */
    OP_COPY,       /* x = y */
    OP_GOTO,       /* goto L */
    OP_IF_LT,      /* if y < z goto L */
    OP_IF_GT,      /* if y > z goto L */
    OP_IF_LE,      /* if y <= z goto L */
    OP_IF_GE,      /* if y >= z goto L */
    OP_IF_EQ,      /* if y == z goto L */
    OP_IF_NE,      /* if y != z goto L */
    OP_IF_TRUE,    /* if x goto L */
    OP_IF_FALSE,   /* ifFalse x goto L */
    OP_PARAM,      /* param x */
    OP_CALL,       /* y = call f, n */
    OP_RETURN,     /* return x */
    OP_READ,       /* read x */
    OP_PRINT,      /* print x */
    OP_STOP,       /* stop */
    OP_FUNC_START, /* function start marker */
    OP_FUNC_END    /* function end marker */
} OpCode;

/* ============================================================================
 * FORWARD DECLARATIONS
 * ============================================================================
 */
typedef struct Symbol Symbol;
typedef struct SymbolTable SymbolTable;
typedef struct Quad Quad;
typedef struct List List;
typedef struct IdList IdList;
typedef struct ParamInfo ParamInfo;
typedef struct Address Address;

/* ============================================================================
 * DATA STRUCTURES
 * ============================================================================
 */

/*
 * struct Symbol
 * Purpose: Represents an entry in the symbol table
 * Fields:
 *   - name: identifier name
 *   - type: data type (INTEGER, STRING, or function signature)
 *   - size: storage size in bytes
 *   - offset: offset from base address
 *   - scope: global, local, param, or func
 *   - nestedTable: pointer to nested symbol table (for functions)
 *   - paramCount: number of parameters (for functions)
 *   - paramTypes: array of parameter types (for functions)
 *   - returnType: return type (for functions)
 *   - isTemp: true if this is a compiler-generated temporary
 *   - initVal: initial value (if any)
 */
struct Symbol
{
    char name[MAX_ID_LEN];
    DataType type;
    int size;
    int offset;
    ScopeType scope;
    SymbolTable *nestedTable;
    int paramCount;
    DataType paramTypes[MAX_PARAMS];
    DataType returnType;
    bool isTemp;
    int intVal;              /* For integer constants */
    char strVal[MAX_ID_LEN]; /* For string literals */
    bool isConst;            /* True if this is a constant */
};

/*
 * struct SymbolTable
 * Purpose: Represents a symbol table as a list of symbols
 * Fields:
 *   - name: name of this symbol table (e.g., "global", function name)
 *   - symbols: array of symbol pointers
 *   - count: number of symbols
 *   - parent: pointer to enclosing symbol table
 *   - currentOffset: running offset for allocation
 */
struct SymbolTable
{
    char name[MAX_ID_LEN];
    Symbol *symbols[MAX_SYMBOLS];
    int count;
    SymbolTable *parent;
    int currentOffset;
};

/*
 * struct Address
 * Purpose: Represents an address in a 3-address code
 * Fields:
 *   - sym: pointer to symbol (for variables/temps)
 *   - intVal: integer constant value
 *   - strVal: string constant value
 *   - isConst: true if this is a constant
 *   - isInt: true if constant is integer
 */
struct Address
{
    Symbol *sym;
    int intVal;
    char strVal[MAX_ID_LEN];
    bool isConst;
    bool isInt;
};

/*
 * struct Quad
 * Purpose: Represents a 3-address code instruction
 * Fields:
 *   - op: operation code
 *   - arg1: first argument
 *   - arg2: second argument (optional)
 *   - result: result address
 *   - target: target quad index (for jumps)
 */
struct Quad
{
    OpCode op;
    Address arg1;
    Address arg2;
    Address result;
    int target; /* For jump instructions */
    bool hasArg2;
};

/*
 * struct List
 * Purpose: List of quad indices for backpatching
 * Fields:
 *   - indices: array of quad indices
 *   - count: number of indices in list
 */
struct List
{
    int indices[MAX_LIST_SIZE];
    int count;
};

/*
 * struct IdList
 * Purpose: List of identifier names during variable declarations
 * Fields:
 *   - names: array of identifier strings
 *   - count: number of identifiers
 */
struct IdList
{
    char names[MAX_SYMBOLS][MAX_ID_LEN];
    int count;
};

/*
 * struct ParamInfo
 * Purpose: Parameter information for function declarations
 * Fields:
 *   - names: array of parameter names
 *   - types: array of parameter types
 *   - count: number of parameters
 */
struct ParamInfo
{
    char names[MAX_PARAMS][MAX_ID_LEN];
    DataType types[MAX_PARAMS];
    int count;
};

/* ============================================================================
 * GLOBAL VARIABLES
 * ============================================================================
 */

/* Global symbol table - the root of all symbol tables */
extern SymbolTable *globalST;

/* Current symbol table - points to the table currently being filled */
extern SymbolTable *currentST;

/* Array of all quads */
extern Quad quadArray[MAX_QUADS];

/* Current index in quad array (next available slot) */
extern int quadIndex;

/* Counter for generating temporary variables */
extern int tempCount;

/* ============================================================================
 * SYMBOL TABLE FUNCTIONS
 * ============================================================================
 */

/*
 * createSymbolTable
 * Purpose: Create a new empty symbol table
 * Input: name - name of the symbol table
 *        parent - pointer to parent symbol table (NULL for global)
 * Output: Pointer to newly created symbol table
 */
SymbolTable *createSymbolTable(const char *name, SymbolTable *parent);

/*
 * lookupSymbol
 * Purpose: Look up a symbol by name in the current scope chain
 * Input: name - identifier name to search for
 * Output: Pointer to symbol if found, NULL otherwise
 * Algorithm: Searches from current table up through parent chain
 */
Symbol *lookupSymbol(const char *name);

/*
 * lookupSymbolInTable
 * Purpose: Look up a symbol in a specific symbol table only
 * Input: st - symbol table to search
 *        name - identifier name to search for
 * Output: Pointer to symbol if found, NULL otherwise
 */
Symbol *lookupSymbolInTable(SymbolTable *st, const char *name);

/*
 * insertSymbol
 * Purpose: Insert a new symbol into the current symbol table
 * Input: name - identifier name
 *        type - data type
 *        scope - scope type
 * Output: Pointer to newly inserted symbol
 */
Symbol *insertSymbol(const char *name, DataType type, ScopeType scope);

/*
 * genTemp
 * Purpose: Generate a new compiler temporary variable
 * Input: type - data type of the temporary
 * Output: Pointer to newly created temporary symbol
 */
Symbol *genTemp(DataType type);

/*
 * updateSymbol
 * Purpose: Update fields of an existing symbol
 * Input: sym - symbol to update
 *        size - new size
 *        offset - new offset
 */
void updateSymbol(Symbol *sym, int size, int offset);

/*
 * printSymbolTable
 * Purpose: Print symbol table in required format
 * Input: st - symbol table to print
 *        file - output file handle
 */
void printSymbolTable(SymbolTable *st, FILE *file);

/*
 * printAllSymbolTables
 * Purpose: Print all symbol tables (global and nested)
 * Input: file - output file handle
 */
void printAllSymbolTables(FILE *file);

/* ============================================================================
 * QUAD ARRAY FUNCTIONS
 * ============================================================================
 */

/*
 * emit
 * Purpose: Add a new quad to the quad array
 * Multiple overloaded forms for different instruction types
 */

/* Binary operation: result = arg1 op arg2 */
void emitBinary(OpCode op, Address result, Address arg1, Address arg2);

/* Unary operation: result = op arg1 */
void emitUnary(OpCode op, Address result, Address arg1);

/* Copy instruction: result = arg1 */
void emitCopy(Address result, Address arg1);

/* Unconditional jump: goto target */
void emitGoto(int target);

/* Conditional jump: if arg1 relop arg2 goto target */
void emitCondJump(OpCode op, Address arg1, Address arg2, int target);

/* Procedure call: result = call func, numParams */
void emitCall(Address result, Address func, int numParams);

/* Parameter: param arg */
void emitParam(Address arg);

/* Return: return arg */
void emitReturn(Address arg);

/* Print: print arg */
void emitPrint(Address arg);

/* Read: read arg */
void emitRead(Address arg);

/* Stop: stop */
void emitStop(void);

/* Function markers */
void emitFuncStart(const char *funcName);
void emitFuncEnd(const char *funcName);

/*
 * printQuadArray
 * Purpose: Print the quad array in required format
 * Input: file - output file handle
 */
void printQuadArray(FILE *file);

/*
 * getNextQuad
 * Purpose: Get the index of the next quad to be generated
 * Output: Current quad index
 */
int getNextQuad(void);

/* ============================================================================
 * LIST FUNCTIONS (for backpatching)
 * ============================================================================
 */

/*
 * makeList
 * Purpose: Create a new list containing only one quad index
 * Input: index - quad index to include
 * Output: Pointer to newly created list
 */
List *makeList(int index);

/*
 * merge
 * Purpose: Concatenate two lists
 * Input: p1 - first list
 *        p2 - second list
 * Output: Pointer to merged list
 */
List *merge(List *p1, List *p2);

/*
 * backpatch
 * Purpose: Insert target label for each quad on the list
 * Input: p - list of quad indices
 *        target - target label (quad index) to insert
 */
void backpatch(List *p, int target);

/* ============================================================================
 * ADDRESS HELPER FUNCTIONS
 * ============================================================================
 */

/*
 * makeSymAddr
 * Purpose: Create an Address from a Symbol
 * Input: sym - symbol pointer
 * Output: Address structure
 */
Address makeSymAddr(Symbol *sym);

/*
 * makeIntAddr
 * Purpose: Create an Address from an integer constant
 * Input: val - integer value
 * Output: Address structure
 */
Address makeIntAddr(int val);

/*
 * makeStrAddr
 * Purpose: Create an Address from a string constant
 * Input: str - string value
 * Output: Address structure
 */
Address makeStrAddr(const char *str);

/*
 * makeEmptyAddr
 * Purpose: Create an empty/null Address
 * Output: Empty Address structure
 */
Address makeEmptyAddr(void);

/* ============================================================================
 * ID LIST HELPER FUNCTIONS
 * ============================================================================
 */

/*
 * createIdList
 * Purpose: Create a new ID list with one identifier
 * Input: name - identifier name
 * Output: Pointer to new IdList
 */
IdList *createIdList(const char *name);

/*
 * appendIdList
 * Purpose: Append an identifier to an existing list
 * Input: list - existing IdList
 *        name - identifier name to add
 * Output: Pointer to updated list
 */
IdList *appendIdList(IdList *list, const char *name);

/* ============================================================================
 * PARAMETER INFO HELPER FUNCTIONS
 * ============================================================================
 */

/*
 * createParamInfo
 * Purpose: Create parameter info from IdList and type
 * Input: ids - list of parameter names
 *        type - parameter type
 * Output: Pointer to new ParamInfo
 */
ParamInfo *createParamInfo(IdList *ids, DataType type);

/*
 * mergeParamInfo
 * Purpose: Merge two ParamInfo structures
 * Input: p1 - first ParamInfo
 *        p2 - second ParamInfo
 * Output: Pointer to merged ParamInfo
 */
ParamInfo *mergeParamInfo(ParamInfo *p1, ParamInfo *p2);

/* ============================================================================
 * UTILITY FUNCTIONS
 * ============================================================================
 */

/*
 * getTypeSize
 * Purpose: Get the size of a data type
 * Input: type - data type
 * Output: Size in bytes
 */
int getTypeSize(DataType type);

/*
 * typeToString
 * Purpose: Convert DataType to string representation
 * Input: type - data type
 * Output: String representation
 */
const char *typeToString(DataType type);

/*
 * scopeToString
 * Purpose: Convert ScopeType to string representation
 * Input: scope - scope type
 * Output: String representation
 */
const char *scopeToString(ScopeType scope);

/*
 * opToString
 * Purpose: Convert OpCode to string for printing
 * Input: op - operation code
 * Output: String representation
 */
const char *opToString(OpCode op);

/*
 * initTranslator
 * Purpose: Initialize all global data structures
 */
void initTranslator(void);

/*
 * generateOutput
 * Purpose: Generate the output file with symbol tables and quads
 * Input: filename - output file name
 */
void generateOutput(const char *filename);

#endif /* GROUP15_PA3_TRANSLATOR_H */
