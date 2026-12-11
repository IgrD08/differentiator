#include "../include/tree.h"
#include "../include/differentiator.h"
#include "../include/DSL.h"

//RECURSIVE DESCENT -- internal functions for parsing mathematical expression
static treeNode_t *getN(const char *string, int *token);
static treeNode_t *getE(const char *string, int *token);
static treeNode_t *getT(const char *string, int *token);
static treeNode_t *getP(const char *string, int *token);
static treeNode_t *getF(const char *string, int *token);
static treeNode_t *getV(const char *string, int *token);
static treeNode_t *getU(const char *string, int *token, char *operation);
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

treeNode_t *getG(const char *fileName)
{
    FILE *filePointer = NULL;

    if (fileOpening(&filePointer, fileName, "r") == 1)
    {
        return NULL;
    }

    struct stat fileInfo;
    if (stat(fileName, &fileInfo) == -1)
        return NULL;

    char *treeBuffer = NULL;
    if ((treeBuffer = (char*)(calloc((size_t)fileInfo.st_size + 1, sizeof(char)))) == NULL)
    {
        fprintf(stderr, "ERROR: allocation error\n");

        return NULL;
    }

    if (fread(treeBuffer, sizeof(char), (size_t)fileInfo.st_size, filePointer) < (size_t)fileInfo.st_size)
    {
        fprintf(stderr, "ERROR: incorrect reading from file\n");

        return NULL;
    }

    closeFile(&filePointer);

    int token = 0;

    treeNode_t *value = getE(treeBuffer, &token);

    if (treeBuffer[token] != '$')
    {
        syntaxError(treeBuffer, &token, '$');
        free(treeBuffer);
        return NULL;
    }

    free(treeBuffer);
    token++;

    return value;
}

treeNode_t *getE(const char *string, int *token)
{
    treeNode_t *value = getT(string, token);

    while (string[*token] == '+' || string[*token] == '-')
    {
        int operation = string[*token];
        (*token)++;

        treeNode_t *secondValue = getT(string, token);

        if (operation == '+')
        {
            treeNode_t *newAdd = _ADD(value, secondValue);
            value = newAdd;
        }
        else if (operation == '-')
        {
            treeNode_t *newSub = _SUB(value, secondValue);
            value = newSub;
        }
    }

    return value;
}

treeNode_t *getT(const char *string, int *token)
{
    treeNode_t *value = getF(string, token);

    while (string[*token] == '*' || string[*token] == '/')
    {
        int operation = string[*token];
        (*token)++;

        treeNode_t *secondValue = getF(string, token);

        if (operation == '*')
        {
            treeNode_t *newMul = _MUL(value, secondValue);
            value = newMul;
        }
        else if (operation == '/')
        {
            treeNode_t *newDiv = _DIV(value, secondValue);
            value = newDiv;
        }
    }

    return value;
}

treeNode_t *getF(const char *string, int *token)
{
    treeNode_t *value = getP(string, token);

    while (string[*token] == '^')
    {
        int operation = string[*token];
        (*token)++;

        treeNode_t *secondValue = getP(string, token);

        if (operation == '^')
        {
            treeNode_t *newPow = _EXP(value, secondValue);
            value = newPow;
        }
    }

    return value;
}

treeNode_t *getP(const char *string, int *token)
{
    if (string[*token] == '-')
    {
        (*token)++;
        return _UNARY_MINUS(getP(string, token));
    }
    else if (string[*token] == '(')
    {
        (*token)++;
        treeNode_t *value = getE(string, token);
        if (string[*token] != ')') syntaxError(string, token, ')');
        (*token)++;

        return value;
    }
    else if ('0' <= string[*token] && string[*token] <= '9') return getN(string, token);
    else if (('A' <= string[*token] && string[*token] <= 'Z') || ('a' <= string[*token] && string[*token] <= 'z') || string[*token] == '-') return getV(string, token);
    else syntaxError(string, token, '0');

    return NULL;
}

treeNode_t *getN(const char *string, int *token)
{
    treeElem_t value = 0;

    while ('0' <= string[*token] && string[*token] <= '9')
    {
        value = value * 10 + string[*token] - '0';

        (*token)++;
    }

    return _NUM(value);
}

treeNode_t *getV(const char *string, int *token)
{
    char *var = NULL;
    int offset = 0;

    sscanf(&(string[*token]), "%m[A-Za-z] %n", &var, &offset);
    *token += offset;

    if (
        !strcmp("sin", var) || !strcmp("cos", var) || !strcmp("tan", var) || !strcmp("cot", var) || !strcmp("arcsin", var) ||
        !strcmp("arccos", var) || !strcmp("arctan", var) || !strcmp("arccot", var) || !strcmp("sinh", var) || !strcmp("cosh", var) ||
        !strcmp("tanh", var) || !strcmp("coth", var) || !strcmp("ln", var) || !strcmp("sqrt", var)
       ) return getU(string, token, var);

    treeNode_t *node = _VAR('x');

    free(var);

    return node;
}

treeNode_t *getU(const char *string, int *token, char *operation)
{
    if (string[*token] != '(') syntaxError(string, token, '(');
    (*token)++;
    treeNode_t *arg = getE(string, token);
    if (string[*token] != ')') syntaxError(string, token, ')');
    (*token)++;
    treeNode_t *node = NULL;

    if      (strcmp(operation, "sin")    == 0) node = _SIN(arg);
    else if (strcmp(operation, "cos")    == 0) node = _COS(arg);
    else if (strcmp(operation, "tan")    == 0) node = _TAN(arg);
    else if (strcmp(operation, "cot")    == 0) node = _COT(arg);
    else if (strcmp(operation, "arcsin") == 0) node = _ARCSIN(arg);
    else if (strcmp(operation, "arccos") == 0) node = _ARCCOS(arg);
    else if (strcmp(operation, "arctan") == 0) node = _ARCTAN(arg);
    else if (strcmp(operation, "arccot") == 0) node = _ARCCOT(arg);
    else if (strcmp(operation, "sinh")   == 0) node = _SINH(arg);
    else if (strcmp(operation, "cosh")   == 0) node = _COSH(arg);
    else if (strcmp(operation, "tanh")   == 0) node = _TANH(arg);
    else if (strcmp(operation, "coth")   == 0) node = _COTH(arg);
    else if (strcmp(operation, "ln")     == 0) node = _LN(arg);
    else if (strcmp(operation, "sqrt")   == 0) node = _SQRT(arg);
    else
    {
        free(operation);
        destroyTree(arg);
        syntaxError(string, token, 's');
    }

    free(operation);
    return node;
}

__attribute__((noreturn)) void syntaxError(const char *string, int *token, char expected)
{
    printf("Syntax error: expected <<%c>>, got <<%c>>\n", expected, string[*token]);

    printf("%s\n", string);

    for (int i = 0; i < *token - 1; i++)
    {
        printf(" ");
    }

    printf("^\n");

    for (int i = 0; i < *token - 1; i++)
    {
        printf(" ");
    }

    printf("\033[032m%c\n\033[0m", expected);

    exit(EXIT_FAILURE);
}
