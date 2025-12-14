#include "Vedaa_Anand_PA4_translator.h"
#include <ctype.h>

extern int yyparse();
extern FILE *yyin;

FILE *asmFile = NULL;
int semanticErrorCount = 0;

typedef struct StringLiteralRec
{
    char *literal;
    char *label;
    struct StringLiteralRec *next;
} StringLiteralRec;

static StringLiteralRec *stringLiteralHead = NULL;
static int stringLiteralCounter = 0;

/* Symbol Table Functions */
symbolTable *createSymbolTable(const char *name, symbolTable *parent)
{
    symbolTable *st = (symbolTable *)malloc(sizeof(symbolTable));
    st->name = strdup(name);
    st->head = NULL;
    st->parent = parent;
    st->currentOffset = 0;
    return st;
}

symbol *insertSymbol(symbolTable *st, const char *name, DataType type, int lineNumber)
{
    if (st == NULL || name == NULL)
    {
        return NULL;
    }

    symbol *existing = lookupSymbol(st, name);
    if (existing != NULL)
    {
        reportSemanticError(lineNumber, "redeclaration of '%s' in scope '%s'", name, st->name);
        return existing;
    }

    symbol *sym = (symbol *)malloc(sizeof(symbol));
    sym->name = strdup(name);
    sym->type = type;
    sym->size = 0;
    switch (type)
    {
    case TYPE_INTEGER:
        sym->size = 4;
        break;
    case TYPE_STRING:
        sym->size = 8;
        break;
    default:
        sym->size = 0;
        break;
    }

    if (st->parent == NULL)
    {
        sym->offset = st->currentOffset;
        st->currentOffset += sym->size;
    }
    else
    {
        st->currentOffset += sym->size;
        sym->offset = -st->currentOffset;
    }
    sym->nestedTable = NULL;
    sym->next = NULL;
    sym->isTemp = 0;
    sym->isParam = 0;
    sym->isRetVal = (strcmp(name, "retVal") == 0);
    sym->paramIndex = -1;
    sym->paramCount = 0;
    sym->returnType = TYPE_VOID;
    sym->owner = st;

    if (st->head == NULL)
    {
        st->head = sym;
    }
    else
    {
        symbol *curr = st->head;
        while (curr->next != NULL)
        {
            curr = curr->next;
        }
        curr->next = sym;
    }

    return sym;
}

symbol *lookupSymbol(symbolTable *st, const char *name)
{
    symbol *curr = st->head;
    while (curr != NULL)
    {
        if (strcmp(curr->name, name) == 0)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

symbol *lookupSymbolRecursive(symbolTable *st, const char *name)
{
    while (st != NULL)
    {
        symbol *sym = lookupSymbol(st, name);
        if (sym != NULL)
        {
            return sym;
        }
        st = st->parent;
    }
    return NULL;
}

symbol *getSymbol(symbolTable *st, const char *name)
{
    return lookupSymbolRecursive(st, name);
}

int getSymbolOffset(symbolTable *st, const char *name)
{
    symbol *sym = lookupSymbolRecursive(st, name);
    if (sym == NULL)
    {
        return 0;
    }
    return sym->offset;
}

void setQuadRelOp(int quadIdx, const char *relop)
{
    extern quad **quadArray;
    extern int quadIndex;

    if (quadIdx < 0 || quadIdx >= quadIndex)
    {
        return;
    }

    quad *q = quadArray[quadIdx];
    if (q == NULL)
    {
        return;
    }

    if (q->relop != NULL)
    {
        free(q->relop);
        q->relop = NULL;
    }

    if (relop != NULL)
    {
        q->relop = strdup(relop);
    }
}

void reportSemanticError(int lineNumber, const char *fmt, ...)
{
    va_list args;
    fprintf(stderr, "Semantic error");
    if (lineNumber > 0)
    {
        fprintf(stderr, " (line %d)", lineNumber);
    }
    fprintf(stderr, ": ");
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
    semanticErrorCount++;
}

int hasSemanticErrors()
{
    return semanticErrorCount > 0;
}

void resetSemanticErrors()

{
    semanticErrorCount = 0;
}

symbol *genTemp(DataType type)
{
    char tempName[20];
    extern int tempCount;
    sprintf(tempName, "t%d", tempCount++);

    extern symbolTable *currentST;
    symbol *temp = insertSymbol(currentST, tempName, type, -1);
    temp->isTemp = 1;
    return temp;
}

void printSymbolTable(symbolTable *st, FILE *fp)
{
    fprintf(fp, "--------------------\n");
    fprintf(fp, "ST:%s, Parent:%s\n", st->name,
            st->parent ? st->parent->name : "null");
    fprintf(fp, "--------------------\n");

    symbol *curr = st->head;
    while (curr != NULL)
    {
        if (!curr->isTemp)
        {
            const char *typeStr = (curr->type == TYPE_INTEGER) ? "int" : (curr->type == TYPE_STRING) ? "string"
                                                                     : (curr->type == TYPE_FUNCTION) ? "func"
                                                                                                     : "void";
            const char *scope = (st->parent == NULL) ? "global" : "local";

            fprintf(fp, "%s, %s, %s, %s\n",
                    curr->name, typeStr, scope,
                    curr->nestedTable ? curr->nestedTable->name : "null");
        }
        curr = curr->next;
    }
    fprintf(fp, "--------------------\n\n");
}

void printAllSymbolTables(symbolTable *st, FILE *fp)
{
    if (st == NULL)
        return;

    printSymbolTable(st, fp);

    symbol *curr = st->head;
    while (curr != NULL)
    {
        if (curr->nestedTable != NULL)
        {
            printAllSymbolTables(curr->nestedTable, fp);
        }
        curr = curr->next;
    }
}

/* Quad Array Functions */
void initQuadArray()
{
    extern quad **quadArray;
    extern int quadCapacity;
    extern int quadIndex;

    quadIndex = 0;
    quadCapacity = 1000;
    quadArray = (quad **)malloc(quadCapacity * sizeof(quad *));

    if (quadArray == NULL)
    {
        fprintf(stderr, "Error: Failed to allocate quad array\n");
        exit(1);
    }

    /* Initialize all pointers to NULL */
    for (int i = 0; i < quadCapacity; i++)
    {
        quadArray[i] = NULL;
    }
}

void addQuad(QuadOp op, const char *arg1, const char *arg2, const char *result)
{
    extern quad **quadArray;
    extern int quadIndex, quadCapacity;

    if (quadIndex >= quadCapacity)
    {
        quadCapacity *= 2;
        quadArray = (quad **)realloc(quadArray, quadCapacity * sizeof(quad *));
    }

    quad *q = (quad *)malloc(sizeof(quad));
    q->op = op;
    q->arg1 = arg1 ? strdup(arg1) : NULL;
    q->arg2 = arg2 ? strdup(arg2) : NULL;
    q->result = result ? strdup(result) : NULL;
    q->relop = NULL;
    q->index = quadIndex;

    quadArray[quadIndex++] = q;
}

const char *opToString(QuadOp op)
{
    switch (op)
    {
    case OP_ASSIGN:
        return "=";
    case OP_ADD:
        return "+";
    case OP_SUB:
        return "-";
    case OP_MUL:
        return "*";
    case OP_DIV:
        return "/";
    case OP_LT:
        return "<";
    case OP_GT:
        return ">";
    case OP_LE:
        return "<=";
    case OP_GE:
        return ">=";
    case OP_EQ:
        return "=";
    case OP_NE:
        return "<>";
    case OP_GOTO:
        return "goto";
    case OP_IF_GOTO:
        return "if";
    case OP_CALL:
        return "call";
    case OP_RETURN:
        return "return";
    case OP_PARAM:
        return "param";
    case OP_READ:
        return "read";
    case OP_PRINT:
        return "print";
    case OP_STOP:
        return "stop";
    default:
        return "unknown";
    }
}

void printQuadArray(FILE *fp)
{
    extern quad **quadArray;
    extern int quadIndex;

    for (int i = 0; i < quadIndex; i++)
    {
        quad *q = quadArray[i];
        fprintf(fp, "%d:\t", i);

        switch (q->op)
        {
        case OP_ASSIGN:
            fprintf(fp, "%s = %s\n", q->result, q->arg1);
            break;
        case OP_ADD:
        case OP_SUB:
        case OP_MUL:
        case OP_DIV:
            fprintf(fp, "%s = %s %s %s\n",
                    q->result, q->arg1, opToString(q->op), q->arg2);
            break;
        case OP_IF_GOTO:
            fprintf(fp, "if %s %s %s goto %s\n",
                    q->arg1 ? q->arg1 : "?",
                    q->relop ? q->relop : "?",
                    q->arg2 ? q->arg2 : "?",
                    q->result ? q->result : "?");
            break;
        case OP_IF_FALSE_GOTO:
            fprintf(fp, "ifFalse %s goto %s\n",
                    q->arg1 ? q->arg1 : "?",
                    q->result ? q->result : "?");
            break;
        case OP_GOTO:
            fprintf(fp, "goto %s\n", q->result ? q->result : "?");
            break;
        case OP_CALL:
            fprintf(fp, "%s = call %s\n", q->result, q->arg1);
            break;
        case OP_RETURN:
            fprintf(fp, "return%s%s\n", q->arg1 ? " " : "", q->arg1 ? q->arg1 : "");
            break;
        case OP_PARAM:
            fprintf(fp, "param %s\n", q->arg1);
            break;
        case OP_PRINT:
            fprintf(fp, "print %s\n", q->arg1 ? q->arg1 : "");
            break;
        case OP_READ:
            fprintf(fp, "read %s\n", q->result ? q->result : "");
            break;
        case OP_STOP:
            fprintf(fp, "stop\n");
            break;
        default:
            fprintf(fp, "unknown operation\n");
        }
    }
}

/* List Functions */
list *makeList(int index)
{
    list *l = (list *)malloc(sizeof(list));
    l->index = index;
    l->next = NULL;
    return l;
}

list *mergeLists(list *l1, list *l2)
{
    if (l1 == NULL)
        return l2;
    if (l2 == NULL)
        return l1;

    list *curr = l1;
    while (curr->next != NULL)
    {
        curr = curr->next;
    }
    curr->next = l2;
    return l1;
}

void backPatch(list *l, int target)
{
    if (l == NULL)
        return;

    extern quad **quadArray;
    extern int quadIndex;
    char buf[20];
    sprintf(buf, "%d", target);

    while (l != NULL)
    {
        if (l->index < quadIndex && quadArray[l->index] != NULL)
        {
            if (quadArray[l->index]->result != NULL)
            {
                free(quadArray[l->index]->result);
            }
            quadArray[l->index]->result = strdup(buf);
        }
        l = l->next;
    }
}

static symbol *resolveSymbol(symbolTable *scope, const char *name)
{
    if (name == NULL)
    {
        return NULL;
    }

    symbol *sym = NULL;
    if (scope != NULL)
    {
        sym = lookupSymbolRecursive(scope, name);
    }

    if (sym == NULL && globalST != NULL)
    {
        sym = lookupSymbolRecursive(globalST, name);
    }

    return sym;
}

static void formatSymbolAddress(const symbol *sym, char *buffer, size_t size)
{
    if (sym == NULL)
    {
        snprintf(buffer, size, "0(%%rbp)");
        return;
    }

    if (sym->owner != NULL && sym->owner->parent == NULL)
    {
        snprintf(buffer, size, "%s(%%rip)", sym->name);
    }
    else
    {
        snprintf(buffer, size, "%d(%%rbp)", sym->offset);
    }
}

static const char *internStringLiteral(const char *literal)
{
    if (literal == NULL)
    {
        return NULL;
    }

    StringLiteralRec *node = stringLiteralHead;
    while (node != NULL)
    {
        if (strcmp(node->literal, literal) == 0)
        {
            return node->label;
        }
        node = node->next;
    }

    StringLiteralRec *newNode = (StringLiteralRec *)malloc(sizeof(StringLiteralRec));
    if (newNode == NULL)
    {
        return NULL;
    }

    newNode->literal = strdup(literal);
    char labelBuf[32];
    sprintf(labelBuf, "str_const_%d", stringLiteralCounter++);
    newNode->label = strdup(labelBuf);
    newNode->next = stringLiteralHead;
    stringLiteralHead = newNode;

    return newNode->label;
}

static char *stripQuotes(const char *literal)
{
    size_t len = strlen(literal);
    if (len >= 2 && literal[0] == '\'' && literal[len - 1] == '\'')
    {
        size_t newLen = len - 2;
        char *buf = (char *)malloc(newLen + 1);
        if (buf == NULL)
        {
            return NULL;
        }
        memcpy(buf, literal + 1, newLen);
        buf[newLen] = '\0';
        return buf;
    }

    return strdup(literal);
}

static char *escapeForAsm(const char *text)
{
    if (text == NULL)
    {
        return NULL;
    }

    size_t extra = 0;
    for (const char *p = text; *p != '\0'; ++p)
    {
        if (*p == '"' || *p == '\\')
        {
            extra++;
        }
    }

    size_t len = strlen(text);
    char *buf = (char *)malloc(len + extra + 1);
    if (buf == NULL)
    {
        return NULL;
    }

    char *dst = buf;
    for (const char *p = text; *p != '\0'; ++p)
    {
        if (*p == '"' || *p == '\\')
        {
            *dst++ = '\\';
        }
        *dst++ = *p;
    }
    *dst = '\0';
    return buf;
}

static void emitStringLiterals(void)
{
    for (StringLiteralRec *node = stringLiteralHead; node != NULL; node = node->next)
    {
        char *raw = stripQuotes(node->literal);
        if (raw == NULL)
        {
            continue;
        }
        char *escaped = escapeForAsm(raw);
        if (escaped != NULL)
        {
            fprintf(asmFile, "    %s: .string \"%s\"\n", node->label, escaped);
            free(escaped);
        }
        free(raw);
    }
}

static void emitGlobalVariables(symbolTable *st)
{
    if (st == NULL)
    {
        return;
    }

    symbol *curr = st->head;
    while (curr != NULL)
    {
        if (!curr->isTemp && curr->type != TYPE_FUNCTION)
        {
            if (curr->type == TYPE_INTEGER)
            {
                fprintf(asmFile, "    %s: .long 0\n", curr->name);
            }
            else if (curr->type == TYPE_STRING)
            {
                fprintf(asmFile, "    %s: .quad 0\n", curr->name);
            }
        }
        curr = curr->next;
    }
}

static void collectStringLiteralsFromQuad(quad *q)
{
    if (q == NULL)
    {
        return;
    }

    if (q->arg1 && isStringLiteral(q->arg1))
    {
        internStringLiteral(q->arg1);
    }
    if (q->arg2 && isStringLiteral(q->arg2))
    {
        internStringLiteral(q->arg2);
    }
    if (q->result && isStringLiteral(q->result))
    {
        internStringLiteral(q->result);
    }
}

static void collectStringLiterals(void)
{
    extern quad **quadArray;
    extern int quadIndex;

    for (int i = 0; i < quadIndex; ++i)
    {
        collectStringLiteralsFromQuad(quadArray[i]);
    }
}

static DataType inferOperandType(symbolTable *scope, const char *operand)
{
    if (operand == NULL)
    {
        return TYPE_VOID;
    }
    if (isNumber(operand))
    {
        return TYPE_INTEGER;
    }
    if (isStringLiteral(operand))
    {
        return TYPE_STRING;
    }

    symbol *sym = resolveSymbol(scope, operand);
    if (sym != NULL)
    {
        return sym->type;
    }

    return TYPE_VOID;
}

static void formatOperand(symbolTable *scope, const char *operand, char *buffer, size_t size)
{
    if (operand == NULL)
    {
        snprintf(buffer, size, "0(%%rbp)");
        return;
    }

    if (isNumber(operand))
    {
        snprintf(buffer, size, "$%s", operand);
        return;
    }

    if (isStringLiteral(operand))
    {
        const char *label = internStringLiteral(operand);
        if (label)
        {
            snprintf(buffer, size, "%s(%%rip)", label);
        }
        else
        {
            snprintf(buffer, size, "0(%%rip)");
        }
        return;
    }

    symbol *sym = resolveSymbol(scope, operand);
    formatSymbolAddress(sym, buffer, size);
}

static const char *jumpForRelop(const char *relop)
{
    if (relop == NULL)
    {
        return "je";
    }
    if (strcmp(relop, "<") == 0)
        return "jl";
    if (strcmp(relop, ">") == 0)
        return "jg";
    if (strcmp(relop, "<=") == 0)
        return "jle";
    if (strcmp(relop, ">=") == 0)
        return "jge";
    if (strcmp(relop, "=") == 0)
        return "je";
    if (strcmp(relop, "<>") == 0)
        return "jne";
    return "je";
}

static void emitAssignment(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->result == NULL)
    {
        return;
    }

    symbol *destSym = resolveSymbol(funcST, q->result);
    char destAddr[64];
    formatSymbolAddress(destSym, destAddr, sizeof destAddr);

    DataType destType = destSym ? destSym->type : TYPE_INTEGER;
    DataType srcType = inferOperandType(funcST, q->arg1);

    if (destType == TYPE_STRING || srcType == TYPE_STRING)
    {
        if (q->arg1 && isStringLiteral(q->arg1))
        {
            const char *label = internStringLiteral(q->arg1);
            if (label != NULL)
            {
                fprintf(asmFile, "    leaq %s(%%rip), %%rax\n", label);
            }
        }
        else if (q->arg1 != NULL)
        {
            char srcBuf[64];
            formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
            fprintf(asmFile, "    movq %s, %%rax\n", srcBuf);
        }
        else
        {
            fprintf(asmFile, "    xorq %%rax, %%rax\n");
        }
        fprintf(asmFile, "    movq %%rax, %s\n", destAddr);
        return;
    }

    if (q->arg1 == NULL)
    {
        fprintf(asmFile, "    movl $0, %s\n", destAddr);
        return;
    }

    if (isNumber(q->arg1))
    {
        fprintf(asmFile, "    movl $%s, %s\n", q->arg1, destAddr);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
        fprintf(asmFile, "    movl %%eax, %s\n", destAddr);
    }
}

static void emitAdd(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->result == NULL)
    {
        return;
    }

    symbol *destSym = resolveSymbol(funcST, q->result);
    if (destSym == NULL)
    {
        return;
    }

    char destAddr[64];
    formatSymbolAddress(destSym, destAddr, sizeof destAddr);

    if (isNumber(q->arg1))
    {
        fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
    }

    if (isNumber(q->arg2))
    {
        fprintf(asmFile, "    addl $%s, %%eax\n", q->arg2);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg2, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    addl %s, %%eax\n", srcBuf);
    }

    fprintf(asmFile, "    movl %%eax, %s\n", destAddr);
}

static void emitSub(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->result == NULL)
    {
        return;
    }

    symbol *destSym = resolveSymbol(funcST, q->result);
    if (destSym == NULL)
    {
        return;
    }

    char destAddr[64];
    formatSymbolAddress(destSym, destAddr, sizeof destAddr);

    if (isNumber(q->arg1))
    {
        fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
    }

    if (isNumber(q->arg2))
    {
        fprintf(asmFile, "    subl $%s, %%eax\n", q->arg2);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg2, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    subl %s, %%eax\n", srcBuf);
    }

    fprintf(asmFile, "    movl %%eax, %s\n", destAddr);
}

static void emitMul(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->result == NULL)
    {
        return;
    }

    symbol *destSym = resolveSymbol(funcST, q->result);
    if (destSym == NULL)
    {
        return;
    }

    char destAddr[64];
    formatSymbolAddress(destSym, destAddr, sizeof destAddr);

    if (isNumber(q->arg1))
    {
        fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
    }

    if (isNumber(q->arg2))
    {
        fprintf(asmFile, "    imull $%s, %%eax\n", q->arg2);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg2, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    imull %s, %%eax\n", srcBuf);
    }

    fprintf(asmFile, "    movl %%eax, %s\n", destAddr);
}

static void emitDiv(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->result == NULL)
    {
        return;
    }

    symbol *destSym = resolveSymbol(funcST, q->result);
    if (destSym == NULL)
    {
        return;
    }

    char destAddr[64];
    formatSymbolAddress(destSym, destAddr, sizeof destAddr);

    if (isNumber(q->arg1))
    {
        fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
    }

    fprintf(asmFile, "    cltd\n");

    if (isNumber(q->arg2))
    {
        fprintf(asmFile, "    movl $%s, %%ecx\n", q->arg2);
        fprintf(asmFile, "    idivl %%ecx\n");
    }
    else
    {
        char srcBuf[64];
        formatOperand(funcST, q->arg2, srcBuf, sizeof srcBuf);
        fprintf(asmFile, "    idivl %s\n", srcBuf);
    }

    fprintf(asmFile, "    movl %%eax, %s\n", destAddr);
}

static void emitIfGoto(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->result == NULL)
    {
        return;
    }

    if (isNumber(q->arg1))
    {
        fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
    }
    else
    {
        char leftBuf[64];
        formatOperand(funcST, q->arg1, leftBuf, sizeof leftBuf);
        fprintf(asmFile, "    movl %s, %%eax\n", leftBuf);
    }

    if (isNumber(q->arg2))
    {
        fprintf(asmFile, "    cmpl $%s, %%eax\n", q->arg2);
    }
    else
    {
        char rightBuf[64];
        formatOperand(funcST, q->arg2, rightBuf, sizeof rightBuf);
        fprintf(asmFile, "    cmpl %s, %%eax\n", rightBuf);
    }

    const char *jump = jumpForRelop(q->relop);
    fprintf(asmFile, "    %s L%s\n", jump, q->result);
}

static void emitReturn(quad *q, symbolTable *funcST)
{
    if (q != NULL && q->arg1 != NULL)
    {
        DataType srcType = inferOperandType(funcST, q->arg1);
        if (srcType == TYPE_STRING || (q->arg1 && isStringLiteral(q->arg1)))
        {
            if (isStringLiteral(q->arg1))
            {
                const char *label = internStringLiteral(q->arg1);
                if (label)
                {
                    fprintf(asmFile, "    leaq %s(%%rip), %%rax\n", label);
                }
            }
            else if (isNumber(q->arg1))
            {
                fprintf(asmFile, "    movq $%s, %%rax\n", q->arg1);
            }
            else
            {
                char srcBuf[64];
                formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
                fprintf(asmFile, "    movq %s, %%rax\n", srcBuf);
            }
        }
        else
        {
            if (isNumber(q->arg1))
            {
                fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
            }
            else
            {
                char srcBuf[64];
                formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
                fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
            }
        }
    }

    fprintf(asmFile, "    leave\n");
    fprintf(asmFile, "    ret\n");
}

static void emitParam(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->arg1 == NULL)
    {
        return;
    }

    DataType argType = inferOperandType(funcST, q->arg1);

    if (argType == TYPE_STRING || isStringLiteral(q->arg1))
    {
        if (isStringLiteral(q->arg1))
        {
            const char *label = internStringLiteral(q->arg1);
            if (label)
            {
                fprintf(asmFile, "    leaq %s(%%rip), %%rax\n", label);
            }
            else
            {
                fprintf(asmFile, "    xorq %%rax, %%rax\n");
            }
        }
        else if (isNumber(q->arg1))
        {
            fprintf(asmFile, "    movq $%s, %%rax\n", q->arg1);
        }
        else
        {
            char srcBuf[64];
            formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
            fprintf(asmFile, "    movq %s, %%rax\n", srcBuf);
        }
        fprintf(asmFile, "    pushq %%rax\n");
    }
    else
    {
        if (isNumber(q->arg1))
        {
            fprintf(asmFile, "    movl $%s, %%eax\n", q->arg1);
        }
        else
        {
            char srcBuf[64];
            formatOperand(funcST, q->arg1, srcBuf, sizeof srcBuf);
            fprintf(asmFile, "    movl %s, %%eax\n", srcBuf);
        }
        fprintf(asmFile, "    pushq %%rax\n");
    }
}

static void emitCall(quad *q, symbolTable *funcST)
{
    if (q == NULL || q->arg1 == NULL)
    {
        return;
    }

    fprintf(asmFile, "    call %s\n", q->arg1);

    extern symbolTable *globalST;
    symbol *funcSym = resolveSymbol(globalST, q->arg1);
    int paramBytes = 0;
    DataType retType = TYPE_INTEGER;
    if (funcSym)
    {
        paramBytes = funcSym->paramCount * 8;
        retType = funcSym->returnType;
    }

    if (paramBytes > 0)
    {
        fprintf(asmFile, "    addq $%d, %%rsp\n", paramBytes);
    }

    if (q->result != NULL && retType != TYPE_VOID)
    {
        symbol *destSym = resolveSymbol(funcST, q->result);
        char destAddr[64];
        formatSymbolAddress(destSym, destAddr, sizeof destAddr);

        if (retType == TYPE_STRING)
        {
            fprintf(asmFile, "    movq %%rax, %s\n", destAddr);
        }
        else
        {
            fprintf(asmFile, "    movl %%eax, %s\n", destAddr);
        }
    }
}

/* Helper Functions */
int isNumber(const char *str)
{
    if (str == NULL || *str == '\0')
        return 0;
    if (*str == '+' || *str == '-')
        str++;
    while (*str)
    {
        if (!isdigit(*str))
            return 0;
        str++;
    }
    return 1;
}

int isStringLiteral(const char *str)
{
    return (str != NULL && str[0] == '\'');
}

/* Assembly Generation */
void generateDataSection()
{
    fprintf(asmFile, ".section .data\n");
    fprintf(asmFile, "    fmt_int: .string \"%%d\\n\"\n");
    fprintf(asmFile, "    fmt_str: .string \"%%s\\n\"\n");
    fprintf(asmFile, "    fmt_read: .string \"%%d\"\n\n");

    if (globalST != NULL)
    {
        emitGlobalVariables(globalST);
    }

    emitStringLiterals();
}

void generateTextSection()
{
    fprintf(asmFile, ".section .text\n");
    fprintf(asmFile, ".globl main\n\n");
}

void generateFunctionPrologue(const char *funcName, symbolTable *funcST)
{
    fprintf(asmFile, "%s:\n", funcName);
    fprintf(asmFile, "    pushq %%rbp\n");
    fprintf(asmFile, "    movq %%rsp, %%rbp\n");

    int localSize = (funcST && funcST->parent != NULL) ? funcST->currentOffset : 0;
    if (localSize > 0)
    {
        fprintf(asmFile, "    subq $%d, %%rsp\n", localSize);
    }
    fprintf(asmFile, "\n");
}

void generateFunctionEpilogue(const char *funcName)
{
    fprintf(asmFile, "    movq %%rbp, %%rsp\n");
    fprintf(asmFile, "    popq %%rbp\n");
    fprintf(asmFile, "    ret\n\n");
}

void generateQuadAssembly(quad *q, symbolTable *funcST)
{
    if (q == NULL)
    {
        return;
    }

    fprintf(asmFile, "L%d:\n", q->index);

    switch (q->op)
    {
    case OP_ASSIGN:
        emitAssignment(q, funcST);
        break;
    case OP_ADD:
        emitAdd(q, funcST);
        break;
    case OP_SUB:
        emitSub(q, funcST);
        break;
    case OP_MUL:
        emitMul(q, funcST);
        break;
    case OP_DIV:
        emitDiv(q, funcST);
        break;
    case OP_PARAM:
        emitParam(q, funcST);
        break;
    case OP_CALL:
        emitCall(q, funcST);
        break;
    case OP_GOTO:
        if (q->result)
        {
            fprintf(asmFile, "    jmp L%s\n", q->result);
        }
        break;
    case OP_IF_GOTO:
        emitIfGoto(q, funcST);
        break;
    case OP_RETURN:
        emitReturn(q, funcST);
        break;
    case OP_STOP:
        fprintf(asmFile, "    movl $0, %%eax\n");
        fprintf(asmFile, "    leave\n");
        fprintf(asmFile, "    ret\n");
        break;
    default:
        fprintf(asmFile, "    # unsupported quad op %d\n", q->op);
        break;
    }
}

void generateAssembly(const char *filename)
{
    asmFile = fopen(filename, "w");
    if (!asmFile)
    {
        fprintf(stderr, "Error opening assembly file\n");
        return;
    }

    collectStringLiterals();
    generateDataSection();
    generateTextSection();

    extern quad **quadArray;
    extern int quadIndex;
    extern symbolTable *globalST;

    generateFunctionPrologue("main", globalST);

    for (int i = 0; i < quadIndex; i++)
    {
        generateQuadAssembly(quadArray[i], globalST);
    }

    if (quadIndex == 0 || (quadArray[quadIndex - 1]->op != OP_STOP && quadArray[quadIndex - 1]->op != OP_RETURN))
    {
        generateFunctionEpilogue("main");
    }

    fclose(asmFile);
}

/* Main Function */
int main(int argc, char **argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin)
    {
        fprintf(stderr, "Error opening input file: %s\n", argv[1]);
        return 1;
    }

    /* Initialize quad array */
    initQuadArray();
    resetSemanticErrors();

    /* Parse the input */
    if (yyparse() != 0 || hasSemanticErrors())
    {
        if (hasSemanticErrors())
        {
            fprintf(stderr, "Compilation halted: semantic errors detected.\n");
        }
        else
        {
            fprintf(stderr, "Parsing failed\n");
        }
        fclose(yyin);
        return 1;
    }

    /* Generate output filenames */
    char outFilename[256];
    char asmFilename[256];

    snprintf(outFilename, sizeof(outFilename), "Vedaa_Anand_PA4_quads.out");
    snprintf(asmFilename, sizeof(asmFilename), "Vedaa_Anand_PA4_quads.asm");

    /* Write symbol tables and quads */
    FILE *outFile = fopen(outFilename, "w");
    if (outFile)
    {
        if (globalST)
        {
            printAllSymbolTables(globalST, outFile);
        }
        printQuadArray(outFile);
        fclose(outFile);
        printf("Generated: %s\n", outFilename);
    }
    else
    {
        fprintf(stderr, "Error creating output file: %s\n", outFilename);
    }

    /* Generate assembly code */
    generateAssembly(asmFilename);
    printf("Generated: %s\n", asmFilename);

    fclose(yyin);
    return 0;
}