/*
 * Group15_PA3_translator.c
 * Implementation of nanoPascal to 3-Address Code Translator
 * Group 15: Vedaa Anand, Riday Chatterjee, Jiyen Khullar
 */

#include "Group15_PA3_translator.h"

/* ============================================================================
 * GLOBAL VARIABLE DEFINITIONS
 * ============================================================================
 */

SymbolTable *globalST = NULL;
SymbolTable *currentST = NULL;
Quad quadArray[MAX_QUADS];
int quadIndex = 0;
int tempCount = 0;

/* Storage for all symbol tables (for printing) */
static SymbolTable *allTables[MAX_SYMBOLS];
static int tableCount = 0;

/* ============================================================================
 * SYMBOL TABLE FUNCTION IMPLEMENTATIONS
 * ============================================================================
 */

SymbolTable *createSymbolTable(const char *name, SymbolTable *parent)
{
    SymbolTable *st = (SymbolTable *)malloc(sizeof(SymbolTable));
    if (!st)
    {
        fprintf(stderr, "Error: Memory allocation failed for symbol table\n");
        exit(1);
    }

    strncpy(st->name, name, MAX_ID_LEN - 1);
    st->name[MAX_ID_LEN - 1] = '\0';
    st->count = 0;
    st->parent = parent;
    st->currentOffset = 0;

    for (int i = 0; i < MAX_SYMBOLS; i++)
    {
        st->symbols[i] = NULL;
    }

    /* Store for later printing */
    if (tableCount < MAX_SYMBOLS)
    {
        allTables[tableCount++] = st;
    }

    return st;
}

Symbol *lookupSymbolInTable(SymbolTable *st, const char *name)
{
    if (!st || !name)
        return NULL;

    for (int i = 0; i < st->count; i++)
    {
        if (st->symbols[i] && strcmp(st->symbols[i]->name, name) == 0)
        {
            return st->symbols[i];
        }
    }
    return NULL;
}

Symbol *lookupSymbol(const char *name)
{
    SymbolTable *st = currentST;

    while (st)
    {
        Symbol *sym = lookupSymbolInTable(st, name);
        if (sym)
            return sym;
        st = st->parent;
    }

    return NULL;
}

Symbol *insertSymbol(const char *name, DataType type, ScopeType scope)
{
    if (!currentST)
    {
        fprintf(stderr, "Error: No current symbol table\n");
        return NULL;
    }

    /* Check if already exists in current table */
    Symbol *existing = lookupSymbolInTable(currentST, name);
    if (existing)
    {
        return existing;
    }

    /* Create new symbol */
    Symbol *sym = (Symbol *)malloc(sizeof(Symbol));
    if (!sym)
    {
        fprintf(stderr, "Error: Memory allocation failed for symbol\n");
        exit(1);
    }

    strncpy(sym->name, name, MAX_ID_LEN - 1);
    sym->name[MAX_ID_LEN - 1] = '\0';
    sym->type = type;
    sym->size = getTypeSize(type);
    sym->offset = currentST->currentOffset;
    sym->scope = scope;
    sym->nestedTable = NULL;
    sym->paramCount = 0;
    sym->returnType = TYPE_VOID;
    sym->isTemp = false;
    sym->intVal = 0;
    sym->strVal[0] = '\0';
    sym->isConst = false;

    /* Update offset */
    currentST->currentOffset += sym->size;

    /* Add to symbol table */
    if (currentST->count < MAX_SYMBOLS)
    {
        currentST->symbols[currentST->count++] = sym;
    }

    return sym;
}

Symbol *genTemp(DataType type)
{
    char tempName[MAX_ID_LEN];
    snprintf(tempName, MAX_ID_LEN, "t%d", tempCount++);

    Symbol *temp = insertSymbol(tempName, type, SCOPE_LOCAL);
    temp->isTemp = true;

    return temp;
}

void updateSymbol(Symbol *sym, int size, int offset)
{
    if (sym)
    {
        sym->size = size;
        sym->offset = offset;
    }
}

void printSymbolTable(SymbolTable *st, FILE *file)
{
    if (!st || !file)
        return;

    fprintf(file, "--------------------\n");
    fprintf(file, "ST:%s, Parent:%s\n", st->name,
            st->parent ? st->parent->name : "null");
    fprintf(file, "--------------------\n");

    for (int i = 0; i < st->count; i++)
    {
        Symbol *sym = st->symbols[i];
        if (!sym || sym->isTemp)
            continue; /* Exclude temps */

        if (sym->type == TYPE_FUNC)
        {
            /* Function entry */
            fprintf(file, "%s, ", sym->name);

            /* Print function signature */
            if (sym->paramCount > 0)
            {
                for (int j = 0; j < sym->paramCount; j++)
                {
                    fprintf(file, "%s", typeToString(sym->paramTypes[j]));
                    if (j < sym->paramCount - 1)
                        fprintf(file, " x ");
                }
            }
            else
            {
                fprintf(file, "void");
            }
            char nestedBuf[MAX_ID_LEN];
            if (sym->nestedTable)
            {
                snprintf(nestedBuf, sizeof(nestedBuf), "ST:%s", sym->nestedTable->name);
            }
            else
            {
                snprintf(nestedBuf, sizeof(nestedBuf), "null");
            }
            fprintf(file, " -> %s, func, %s\n", typeToString(sym->returnType), nestedBuf);
        }
        else
        {
            /* Variable entry */
            fprintf(file, "%s, %s, %s, %s\n",
                    sym->name,
                    typeToString(sym->type),
                    scopeToString(sym->scope),
                    sym->nestedTable ? sym->nestedTable->name : "null");
        }
    }
}

void printAllSymbolTables(FILE *file)
{
    if (!globalST || !file)
        return;

    /* Print global first */
    printSymbolTable(globalST, file);

    /* Then print other symbol tables in creation order, but skip global */
    for (int i = 0; i < tableCount; i++)
    {
        if (allTables[i] == globalST)
            continue;
        printSymbolTable(allTables[i], file);
    }
}

/* ============================================================================
 * ADDRESS HELPER FUNCTION IMPLEMENTATIONS
 * ============================================================================
 */

Address makeSymAddr(Symbol *sym)
{
    Address addr;
    memset(&addr, 0, sizeof(Address));
    addr.sym = sym;
    addr.isConst = false;
    return addr;
}

Address makeIntAddr(int val)
{
    Address addr;
    memset(&addr, 0, sizeof(Address));
    addr.sym = NULL;
    addr.intVal = val;
    addr.isConst = true;
    addr.isInt = true;
    return addr;
}

Address makeStrAddr(const char *str)
{
    Address addr;
    memset(&addr, 0, sizeof(Address));
    addr.sym = NULL;
    strncpy(addr.strVal, str, MAX_ID_LEN - 1);
    addr.strVal[MAX_ID_LEN - 1] = '\0';
    addr.isConst = true;
    addr.isInt = false;
    return addr;
}

Address makeEmptyAddr(void)
{
    Address addr;
    memset(&addr, 0, sizeof(Address));
    addr.sym = NULL;
    addr.isConst = false;
    return addr;
}

/* Helper to get address as string for printing */
static void addrToString(Address addr, char *buf, int bufSize)
{
    if (addr.isConst)
    {
        if (addr.isInt)
        {
            snprintf(buf, bufSize, "%d", addr.intVal);
        }
        else
        {
            /* Put quotes around string constants for clarity */
            snprintf(buf, bufSize, "'%s'", addr.strVal);
        }
    }
    else if (addr.sym)
    {
        snprintf(buf, bufSize, "%s", addr.sym->name);
    }
    else
    {
        snprintf(buf, bufSize, "-");
    }
}

/* ============================================================================
 * QUAD ARRAY FUNCTION IMPLEMENTATIONS
 * ============================================================================
 */

void emitBinary(OpCode op, Address result, Address arg1, Address arg2)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = op;
    q->arg1 = arg1;
    q->arg2 = arg2;
    q->result = result;
    q->hasArg2 = true;
    q->target = -1;
}

void emitUnary(OpCode op, Address result, Address arg1)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = op;
    q->arg1 = arg1;
    q->arg2 = makeEmptyAddr();
    q->result = result;
    q->hasArg2 = false;
    q->target = -1;
}

void emitCopy(Address result, Address arg1)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_COPY;
    q->arg1 = arg1;
    q->arg2 = makeEmptyAddr();
    q->result = result;
    q->hasArg2 = false;
    q->target = -1;
}

void emitGoto(int target)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_GOTO;
    q->arg1 = makeEmptyAddr();
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = target;
}

void emitCondJump(OpCode op, Address arg1, Address arg2, int target)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = op;
    q->arg1 = arg1;
    q->arg2 = arg2;
    q->result = makeEmptyAddr();
    q->hasArg2 = true;
    q->target = target;
}

void emitCall(Address result, Address func, int numParams)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_CALL;
    q->arg1 = func;
    q->arg2 = makeIntAddr(numParams);
    q->result = result;
    q->hasArg2 = true;
    q->target = -1;
}

void emitParam(Address arg)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_PARAM;
    q->arg1 = arg;
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

void emitReturn(Address arg)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_RETURN;
    q->arg1 = arg;
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

void emitPrint(Address arg)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_PRINT;
    q->arg1 = arg;
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

void emitRead(Address arg)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_READ;
    q->arg1 = arg;
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

void emitStop(void)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_STOP;
    q->arg1 = makeEmptyAddr();
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

void emitFuncStart(const char *funcName)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_FUNC_START;
    q->arg1 = makeStrAddr(funcName);
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

void emitFuncEnd(const char *funcName)
{
    if (quadIndex >= MAX_QUADS)
    {
        fprintf(stderr, "Error: Quad array overflow\n");
        exit(1);
    }

    Quad *q = &quadArray[quadIndex++];
    q->op = OP_FUNC_END;
    q->arg1 = makeStrAddr(funcName);
    q->arg2 = makeEmptyAddr();
    q->result = makeEmptyAddr();
    q->hasArg2 = false;
    q->target = -1;
}

int getNextQuad(void)
{
    return quadIndex;
}

void printQuadArray(FILE *file)
{
    char arg1Buf[MAX_ID_LEN], arg2Buf[MAX_ID_LEN], resultBuf[MAX_ID_LEN];

    for (int i = 0; i < quadIndex; i++)
    {
        Quad *q = &quadArray[i];
        addrToString(q->arg1, arg1Buf, MAX_ID_LEN);
        addrToString(q->arg2, arg2Buf, MAX_ID_LEN);
        addrToString(q->result, resultBuf, MAX_ID_LEN);

        fprintf(file, "%d:\t", i);

        switch (q->op)
        {
        case OP_PLUS:
            fprintf(file, "%s = %s + %s\n", resultBuf, arg1Buf, arg2Buf);
            break;
        case OP_MINUS:
            fprintf(file, "%s = %s - %s\n", resultBuf, arg1Buf, arg2Buf);
            break;
        case OP_MULT:
            fprintf(file, "%s = %s * %s\n", resultBuf, arg1Buf, arg2Buf);
            break;
        case OP_DIV:
            fprintf(file, "%s = %s / %s\n", resultBuf, arg1Buf, arg2Buf);
            break;
        case OP_UMINUS:
            fprintf(file, "%s = -%s\n", resultBuf, arg1Buf);
            break;
        case OP_COPY:
            fprintf(file, "%s = %s\n", resultBuf, arg1Buf);
            break;
        case OP_GOTO:
            fprintf(file, "goto %d\n", q->target);
            break;
        case OP_IF_LT:
            fprintf(file, "if %s < %s goto %d\n", arg1Buf, arg2Buf, q->target);
            break;
        case OP_IF_GT:
            fprintf(file, "if %s > %s goto %d\n", arg1Buf, arg2Buf, q->target);
            break;
        case OP_IF_LE:
            fprintf(file, "if %s <= %s goto %d\n", arg1Buf, arg2Buf, q->target);
            break;
        case OP_IF_GE:
            fprintf(file, "if %s >= %s goto %d\n", arg1Buf, arg2Buf, q->target);
            break;
        case OP_IF_EQ:
            fprintf(file, "if %s == %s goto %d\n", arg1Buf, arg2Buf, q->target);
            break;
        case OP_IF_NE:
            fprintf(file, "if %s != %s goto %d\n", arg1Buf, arg2Buf, q->target);
            break;
        case OP_IF_TRUE:
            fprintf(file, "if %s goto %d\n", arg1Buf, q->target);
            break;
        case OP_IF_FALSE:
            fprintf(file, "ifFalse %s goto %d\n", arg1Buf, q->target);
            break;
        case OP_PARAM:
            fprintf(file, "param %s\n", arg1Buf);
            break;
        case OP_CALL:
            fprintf(file, "%s = call %s, %s\n", resultBuf, arg1Buf, arg2Buf);
            break;
        case OP_RETURN:
            fprintf(file, "return %s\n", arg1Buf);
            break;
        case OP_READ:
            fprintf(file, "read %s\n", arg1Buf);
            break;
        case OP_PRINT:
            fprintf(file, "print %s\n", arg1Buf);
            break;
        case OP_STOP:
            fprintf(file, "stop\n");
            break;
        case OP_FUNC_START:
            /* arg1 is a string constant holding the function name -> print without quotes */
            if (q->arg1.isConst && !q->arg1.isInt && strlen(q->arg1.strVal) > 0)
            {
                fprintf(file, "func begin %s\n", q->arg1.strVal);
            }
            else
            {
                fprintf(file, "func begin %s\n", arg1Buf);
            }
            break;
        case OP_FUNC_END:
            if (q->arg1.isConst && !q->arg1.isInt && strlen(q->arg1.strVal) > 0)
            {
                fprintf(file, "func end %s\n", q->arg1.strVal);
            }
            else
            {
                fprintf(file, "func end %s\n", arg1Buf);
            }
            break;
        default:
            fprintf(file, "unknown op\n");
            break;
        }
    }
}

/* ============================================================================
 * LIST FUNCTION IMPLEMENTATIONS (for backpatching)
 * ============================================================================
 */

List *makeList(int index)
{
    List *list = (List *)malloc(sizeof(List));
    if (!list)
    {
        fprintf(stderr, "Error: Memory allocation failed for list\n");
        exit(1);
    }

    list->indices[0] = index;
    list->count = 1;

    return list;
}

List *merge(List *p1, List *p2)
{
    if (!p1 && !p2)
        return NULL;
    if (!p1)
        return p2;
    if (!p2)
        return p1;

    List *merged = (List *)malloc(sizeof(List));
    if (!merged)
    {
        fprintf(stderr, "Error: Memory allocation failed for list\n");
        exit(1);
    }

    merged->count = 0;

    for (int i = 0; i < p1->count && merged->count < MAX_LIST_SIZE; i++)
    {
        merged->indices[merged->count++] = p1->indices[i];
    }

    for (int i = 0; i < p2->count && merged->count < MAX_LIST_SIZE; i++)
    {
        merged->indices[merged->count++] = p2->indices[i];
    }

    return merged;
}

void backpatch(List *p, int target)
{
    if (!p)
        return;

    for (int i = 0; i < p->count; i++)
    {
        int idx = p->indices[i];
        if (idx >= 0 && idx < quadIndex)
        {
            quadArray[idx].target = target;
        }
    }
}

/* ============================================================================
 * ID LIST HELPER FUNCTION IMPLEMENTATIONS
 * ============================================================================
 */

IdList *createIdList(const char *name)
{
    IdList *list = (IdList *)malloc(sizeof(IdList));
    if (!list)
    {
        fprintf(stderr, "Error: Memory allocation failed for IdList\n");
        exit(1);
    }

    strncpy(list->names[0], name, MAX_ID_LEN - 1);
    list->names[0][MAX_ID_LEN - 1] = '\0';
    list->count = 1;

    return list;
}

IdList *appendIdList(IdList *list, const char *name)
{
    if (!list)
    {
        return createIdList(name);
    }

    if (list->count < MAX_SYMBOLS)
    {
        strncpy(list->names[list->count], name, MAX_ID_LEN - 1);
        list->names[list->count][MAX_ID_LEN - 1] = '\0';
        list->count++;
    }

    return list;
}

/* ============================================================================
 * PARAMETER INFO HELPER FUNCTION IMPLEMENTATIONS
 * ============================================================================
 */

ParamInfo *createParamInfo(IdList *ids, DataType type)
{
    ParamInfo *info = (ParamInfo *)malloc(sizeof(ParamInfo));
    if (!info)
    {
        fprintf(stderr, "Error: Memory allocation failed for ParamInfo\n");
        exit(1);
    }

    info->count = 0;

    if (ids)
    {
        for (int i = 0; i < ids->count && info->count < MAX_PARAMS; i++)
        {
            strncpy(info->names[info->count], ids->names[i], MAX_ID_LEN - 1);
            info->names[info->count][MAX_ID_LEN - 1] = '\0';
            info->types[info->count] = type;
            info->count++;
        }
    }

    return info;
}

ParamInfo *mergeParamInfo(ParamInfo *p1, ParamInfo *p2)
{
    if (!p1 && !p2)
        return NULL;
    if (!p1)
        return p2;
    if (!p2)
        return p1;

    ParamInfo *merged = (ParamInfo *)malloc(sizeof(ParamInfo));
    if (!merged)
    {
        fprintf(stderr, "Error: Memory allocation failed for ParamInfo\n");
        exit(1);
    }

    merged->count = 0;

    for (int i = 0; i < p1->count && merged->count < MAX_PARAMS; i++)
    {
        strncpy(merged->names[merged->count], p1->names[i], MAX_ID_LEN - 1);
        merged->names[merged->count][MAX_ID_LEN - 1] = '\0';
        merged->types[merged->count] = p1->types[i];
        merged->count++;
    }

    for (int i = 0; i < p2->count && merged->count < MAX_PARAMS; i++)
    {
        strncpy(merged->names[merged->count], p2->names[i], MAX_ID_LEN - 1);
        merged->names[merged->count][MAX_ID_LEN - 1] = '\0';
        merged->types[merged->count] = p2->types[i];
        merged->count++;
    }

    return merged;
}

/* ============================================================================
 * UTILITY FUNCTION IMPLEMENTATIONS
 * ============================================================================
 */

int getTypeSize(DataType type)
{
    switch (type)
    {
    case TYPE_INT:
        return SIZE_OF_INT;
    case TYPE_STR:
        return SIZE_OF_STR;
    case TYPE_FUNC:
        return 0; /* Functions don't have storage */
    default:
        return 0;
    }
}

const char *typeToString(DataType type)
{
    switch (type)
    {
    case TYPE_INT:
        return "int";
    case TYPE_STR:
        return "string";
    case TYPE_VOID:
        return "void";
    case TYPE_FUNC:
        return "func";
    default:
        return "unknown";
    }
}

const char *scopeToString(ScopeType scope)
{
    switch (scope)
    {
    case SCOPE_GLOBAL:
        return "global";
    case SCOPE_LOCAL:
        return "local";
    case SCOPE_PARAM:
        return "param";
    case SCOPE_FUNC:
        return "func";
    default:
        return "unknown";
    }
}

const char *opToString(OpCode op)
{
    switch (op)
    {
    case OP_PLUS:
        return "+";
    case OP_MINUS:
        return "-";
    case OP_MULT:
        return "*";
    case OP_DIV:
        return "/";
    case OP_UMINUS:
        return "-";
    case OP_COPY:
        return "=";
    case OP_GOTO:
        return "goto";
    case OP_IF_LT:
        return "<";
    case OP_IF_GT:
        return ">";
    case OP_IF_LE:
        return "<=";
    case OP_IF_GE:
        return ">=";
    case OP_IF_EQ:
        return "==";
    case OP_IF_NE:
        return "!=";
    case OP_IF_TRUE:
        return "if";
    case OP_IF_FALSE:
        return "ifFalse";
    case OP_PARAM:
        return "param";
    case OP_CALL:
        return "call";
    case OP_RETURN:
        return "return";
    case OP_READ:
        return "read";
    case OP_PRINT:
        return "print";
    case OP_STOP:
        return "stop";
    case OP_FUNC_START:
        return "func_start";
    case OP_FUNC_END:
        return "func_end";
    default:
        return "unknown";
    }
}

void initTranslator(void)
{
    /* Initialize global symbol table */
    globalST = createSymbolTable("global", NULL);
    currentST = globalST;

    /* Reset quad array */
    quadIndex = 0;
    tempCount = 0;
}

void generateOutput(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        fprintf(stderr, "Error: Cannot open output file %s\n", filename);
        return;
    }

    /* Print all symbol tables */
    printAllSymbolTables(file);

    /* Print TAC */
    fprintf(file, "\n");
    printQuadArray(file);

    fclose(file);
}
