#include "../include/tree.h"
#include "../include/differentiator.h"
#include "../include/DSL.h"

//INFIX READ -- old version of parsing function, ready for using, if it's necessary
// static treeNode_t *loadNode(char *treeBuffer, int *index);
// static treeNode_t *createNodeWithCorrectType(char *string, treeNode_t *left, treeNode_t *right);
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//RECURSIVE DESCENT -- internal functions for parsing mathematical expression
static treeNode_t *getN(const char *string, int *token);
static treeNode_t *getE(const char *string, int *token);
static treeNode_t *getT(const char *string, int *token);
static treeNode_t *getP(const char *string, int *token);
static treeNode_t *getF(const char *string, int *token);
static treeNode_t *getV(const char *string, int *token);
static treeNode_t *getU(const char *string, int *token, char *operation);
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//TEX FUNCTIONS -- internal functions for tex dump
static void texNodeDump(treeNode_t *node, FILE *filePointer, int  priority);
static void texPrefixOperationPrint(treeNode_t *node, FILE *filePointer, differentiatorOperations_t operation, int priority);
static void texInfixOperationPrint(treeNode_t *node, FILE *filePointer, differentiatorOperations_t operation);
static int determinePriority(differentiatorOperations_t operation);
static int getRandomValue(int value);
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//TEX FUNCTIONS -- internal functions for differentiation
static void expandDiffs(treeNode_t *node, const char differentiationVariable);
static treeNode_t *applyDiffRule(treeNode_t *node, const char differentiationVariable);
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

static treeNode_t *texRoot = NULL;
static FILE *texFile = NULL;
static const char *funnyPhrases[] = {
                                     "Очевидно, что от предыдущего шага можно перейти к:\n", "Путем несложных математических преобразований получим:\n", "Нетрудно заметить, что выражение можно упростить до:\n"
                                    };

//INFIX READ -- old version of parsing function, ready for using, if it's necessary
// treeNode_t *loadTree(const char *fileName)
// {
//     FILE *filePointer = NULL;
//
//     if (fileOpening(&filePointer, fileName, "r") == 1)
//     {
//         return NULL;
//     }
//
//     struct stat fileInfo;
//     if (stat(fileName, &fileInfo) == -1)
//         return NULL;
//
//     char *treeBuffer = NULL;
//     if ((treeBuffer = (char *)(calloc((size_t)fileInfo.st_size + 1, sizeof(char)))) == NULL)
//     {
//         fprintf(stderr, "ERROR: allocation error\n");
//
//         return NULL;
//     }
//
//     if (fread(treeBuffer, sizeof(char), (size_t)fileInfo.st_size, filePointer) < (size_t)fileInfo.st_size)
//     {
//         fprintf(stderr, "ERROR: incorrect reading from file\n");
//
//         return NULL;
//     }
//
//     closeFile(&filePointer);
//
//     int index = 0;
//     treeNode_t *root = NULL;
//     if ((root = loadNode(treeBuffer, &index)) == NULL)
//     {
//         fprintf(stderr, "ERROR: can't load node:\n");
//
//         return NULL;
//     }
//
//     free(treeBuffer);
//
//     return root;
// }
//
// treeNode_t *loadNode(char *treeBuffer, int *index)
// {
//     if (treeBuffer[*index] == '\0')
//     {
//         return NULL;
//     }
//
//     if (treeBuffer[*index] != '(')
//     {
//         return NULL;
//     }
//
//     (*index)++;
//
//     char string[257] = {};
//
//     treeNode_t *left  = NULL;
//     treeNode_t *right = NULL;
//
//     if (treeBuffer[*index] == '(')
//     {
//         left = loadNode(treeBuffer, index);
//     }
//
//     if (sscanf(&treeBuffer[*index], "%256[^()]", string) < 0)
//     {
//         fprintf(stderr, "ERROR: incorrect reading from buffer\n");
//
//         return NULL;
//     }
//
//     *index += (int)strlen(string);
//
//     if (treeBuffer[*index] == '(')
//     {
//         right = loadNode(treeBuffer, index);
//     }
//
//     if (treeBuffer[*index] == ')')
//     {
//         (*index)++;
//     }
//
//     return createNodeWithCorrectType(string, left, right);
// }
//
// treeNode_t *createNodeWithCorrectType(char *string, treeNode_t *left, treeNode_t *right)
// {
//     char *endPointer = NULL;
//     treeElem_t value = strtod(string, &endPointer);
//
//     if (endPointer != string && *endPointer == '\0')
//     {
//         return _NUM(value);
//     }
//
//     if (strcmp(string, "+")      == 0) return _ADD(left, right);
//     if (strcmp(string, "-") == 0 && left != NULL) return _SUB(left, right);
//     if (strcmp(string, "*")      == 0) return _MUL(left, right);
//     if (strcmp(string, "/")      == 0) return _DIV(left, right);
//     if (strcmp(string, "^")      == 0) return _EXP(left, right);
//     if (strcmp(string, "sin")    == 0) return _SIN(      right);
//     if (strcmp(string, "cos")    == 0) return _COS(      right);
//     if (strcmp(string, "tan")    == 0) return _TAN(      right);
//     if (strcmp(string, "cot")    == 0) return _COT(      right);
//     if (strcmp(string, "arcsin") == 0) return _ARCSIN(   right);
//     if (strcmp(string, "arccos") == 0) return _ARCCOS(   right);
//     if (strcmp(string, "arctan") == 0) return _ARCTAN(   right);
//     if (strcmp(string, "arccot") == 0) return _ARCCOT(   right);
//     if (strcmp(string, "sinh")   == 0) return _SINH(     right);
//     if (strcmp(string, "cosh")   == 0) return _COSH(     right);
//     if (strcmp(string, "tanh")   == 0) return _TANH(     right);
//     if (strcmp(string, "coth")   == 0) return _COTH(     right);
//     if (strcmp(string, "ln")     == 0) return _LN(       right);
//     if (strcmp(string, "sqrt")   == 0) return _SQRT(     right);
//     if (strcmp(string, "-")      == 0) return _UNARY_MINUS(right);
//
//     return _VAR('x');
// }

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
    if ((treeBuffer = (char *)(calloc((size_t)fileInfo.st_size + 1, sizeof(char)))) == NULL)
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
    if (string[*token] == '(')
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

    sscanf(&(string[*token]), "%m[A-Za-z-] %n", &var, &offset);
    *token += offset;

    if (
        !strcmp("sin", var) || !strcmp("cos", var) || !strcmp("tan", var) || !strcmp("cot", var) || !strcmp("arcsin", var) ||
        !strcmp("arccos", var) || !strcmp("arctan", var) || !strcmp("arccot", var) || !strcmp("sinh", var) || !strcmp("cosh", var) ||
        !strcmp("tanh", var) || !strcmp("coth", var) || !strcmp("ln", var) || !strcmp("sqrt", var) || !strcmp("-", var)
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
    else if (strcmp(operation, "-")      == 0) node = _UNARY_MINUS(arg);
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

treeNode_t *differentiate(treeNode_t *node, const char differentiationVariable)
{
    treeNode_t *diffRoot = _DIFF(copyTree(node));
    texRoot = diffRoot;

    fprintf(texFile, "Продифференцируем простенькое выражение:");

    fprintf(texFile, "\n\\[\n");
    texNodeDump(node, texFile, -1);
    fprintf(texFile, "\n\\]\n");

    expandDiffs(diffRoot, 'x');

    return diffRoot;
}

void expandDiffs(treeNode_t *node, const char differentiationVariable)
{
    if (node == NULL) return;

    if (node->type == OP && node->data.op == DIFF)
    {
        treeNode_t *child = node->right;
        treeNode_t *subTree = applyDiffRule(child, differentiationVariable);

        destroyTree(child);
        *node = *subTree;

        free(subTree);

        texPlayfulDump(texRoot);
    }

    expandDiffs(node->left, differentiationVariable);
    expandDiffs(node->right, differentiationVariable);

    return;
}

treeNode_t *applyDiffRule(treeNode_t *node, const char differentiationVariable)
{
    switch (node->type)
    {
        case NUM:

            return _NUM(0);

            break;

        case VAR:

            return (node->data.var == differentiationVariable) ? _NUM(1) : _NUM(0);

            break;

        case  OP:

            switch (node->data.op)
            {
                case ADD:

                    return _ADD(_DL(node), _DR(node));

                case SUB:

                    return _SUB(_DL(node), _DR(node));

                case MUL:

                    return _ADD(_MUL(_DL(node), _CR(node)) , _MUL(_CL(node), _DR(node)));

                case DIV:

                    return _DIV(_SUB(_MUL(_DL(node), _CR(node)) , _MUL(_CL(node), _DR(node))), _EXP(_CR(node), _NUM(2)));

                case EXP:

                    return _MUL(_EXP(_CL(node), _CR(node)), _ADD(_DIV(_MUL(_DL(node), _CR(node)), _CL(node)), _MUL(_LN(_CL(node)), _DR(node))));

                case SIN:

                    return _MUL(_COS(_CR(node)), _DR(node));

                case COS:

                    return _MUL(_SIN(_CR(node)), _MUL(_NUM(-1), _DR(node)));

                case TAN:

                    return _MUL(_DR(node), _DIV(_NUM(1), _EXP(_COS(_CR(node)), _NUM(2))));

                case COT:

                    return _UNARY_MINUS(_MUL(_DR(node), _DIV(_NUM(1), _EXP(_SIN(_CR(node)), _NUM(2)))));

                case ARCSIN:

                    return _MUL(_DR(node), _DIV(_NUM(1), _SQRT(_SUB(_NUM(1), _EXP(_CR(node), _NUM(2))))));

                case ARCCOS:

                    return _UNARY_MINUS(_MUL(_DR(node), _DIV(_NUM(1), _SQRT(_SUB(_NUM(1), _EXP(_CR(node), _NUM(2)))))));

                case ARCTAN:

                    return _MUL(_DR(node), _DIV(_NUM(1), _ADD(_NUM(1), _EXP(_CR(node), _NUM(2)))));

                case ARCCOT:

                    return _UNARY_MINUS(_MUL(_DR(node), _DIV(_NUM(1), _ADD(_NUM(1), _EXP(_CR(node), _NUM(2))))));

                case SINH:

                    return _MUL(_COSH(_CR(node)), _DR(node));

                case COSH:

                    return _MUL(_SINH(_CR(node)), _DR(node));

                case TANH:

                    return _MUL(_DR(node), _DIV(_NUM(1), _EXP(_COSH(_CR(node)), _NUM(2))));

                case COTH:

                    return _UNARY_MINUS(_MUL(_DR(node), _DIV(_NUM(1), _EXP(_SINH(_CR(node)), _NUM(2)))));

                case LN:

                    return _DIV(_DR(node), _CR(node));

                case SQRT:

                    return _DIV(_DR(node), _MUL(_NUM(2), _SQRT(_CR(node))));

                case UNARY_MINUS:

                    return _UNARY_MINUS(_DR(node));

                default:

                    break;
            }

            break;

        default:

            break;
    }

    destroyTree(node);

    return NULL;
}

treeNode_t *copyTree(treeNode_t *node)
{
    if (node == NULL) return NULL;

    return createNode(node->type,  node->data,  copyTree(node->left), copyTree(node->right));
}

treeNode_t *optimize(treeNode_t *node)
{
    uint64_t hash = 5381;
    uint64_t oldHash = 0;

    while (oldHash != hash)
    {
        oldHash = hash;
        hash = 5381;

        constantOptimization(node);
        neutralElementOptimization(node);

        recountHash(node, &hash);
    }

    return node;
}

treeNode_t *constantOptimization(treeNode_t *node)
{
    if (node == NULL) return NULL;

    if (node->left != NULL)  constantOptimization(node->left);
    if (node->right != NULL) constantOptimization(node->right);

    if (node->type != OP) return node;

    if (node->left != NULL && node->right != NULL && node->left->type == NUM && node->right->type == NUM)
    {
        node->type = NUM;

        switch (node->data.op)
        {
            case ADD:

                node->data.val = node->left->data.val + node->right->data.val;
                break;

            case SUB:

                node->data.val = node->left->data.val - node->right->data.val;
                break;

            case MUL:

                node->data.val = node->left->data.val * node->right->data.val;
                break;

            case DIV:

                node->data.val = node->left->data.val / node->right->data.val;
                break;

            case EXP:

                node->data.val = pow(node->left->data.val, node->right->data.val);
                break;

            default:

                break;
        }

        free(node->left);
        free(node->right);

        node->left = NULL;
        node->right = NULL;
    }
    else if (node->left == NULL && node->right != NULL && node->right->type == NUM)
    {
        node->type = NUM;

        switch (node->data.op)
        {
            case SIN:

                node->data.val = sin(node->right->data.val);
                break;

            case COS:

                node->data.val = cos(node->right->data.val);
                break;

            case TAN:

                node->data.val = tan(node->right->data.val);
                break;

            case COT:

                node->data.val = 1.0 / tan(node->right->data.val);
                break;

            case ARCSIN:

                node->data.val = asin(node->right->data.val);
                break;

            case ARCCOS:

                node->data.val = acos(node->right->data.val);
                break;

            case ARCTAN:

                node->data.val = atan(node->right->data.val);
                break;

            case ARCCOT:

                node->data.val = atan(1.0 / (node->right->data.val));
                break;

            case SINH:

                node->data.val = sinh((node->right->data.val));
                break;

            case COSH:

                node->data.val = cosh((node->right->data.val));
                break;

            case TANH:

                node->data.val = tanh((node->right->data.val));
                break;

            case COTH:

                node->data.val = 1.0 / tanh((node->right->data.val));
                break;

            case LN:

                node->data.val = log(node->right->data.val);
                break;

            case SQRT:

                node->data.val = sqrt((node->right->data.val));
                break;

            case UNARY_MINUS:

                node->data.val = -(node->right->data.val);
                break;

            default:

                break;
        }

        free(node->right);
        node->right = NULL;
    }

    return node;
}

treeNode_t *neutralElementOptimization(treeNode_t *node)
{
    if (node == NULL) return NULL;

    if (node->left != NULL)  neutralElementOptimization(node->left);
    if (node->right != NULL) neutralElementOptimization(node->right);

    if (node->left == NULL || node->right == NULL) return node;

    if (node->left->type == NUM || node->right->type == NUM)
    {
        switch (node->data.op)
        {
            case ADD:

                if (node->left->type == NUM && node->left->data.val == 0)
                {
                    treeNode_t *old = node->right;
                    free(node->left);

                    *node = *old;
                    free(old);
                }
                else if (node->right->type == NUM && node->right->data.val == 0)
                {
                    treeNode_t *old = node->left;
                    free(node->right);

                    *node = *old;
                    free(old);
                }

                break;

            case SUB:

                if (node->left->type == NUM && node->left->data.val == 0)
                {
                    treeNode_t *old = node->right;
                    free(node->left);

                    *node = *old;
                    free(old);
                }
                else if (node->right->type == NUM && node->right->data.val == 0)
                {
                    treeNode_t *old = node->left;
                    free(node->right);

                    *node = *old;
                    free(old);
                }

                break;

            case MUL:

                if ((node->left->type == NUM && node->left->data.val == 0) || (node->right->type == NUM && node->right->data.val == 0))
                {
                    deleteNode(node->left);
                    deleteNode(node->right);

                    node->left  = NULL;
                    node->right = NULL;

                    node->type = NUM;
                    node->data.val = 0;
                }
                else if (node->left->type == NUM && node->left->data.val == 1)
                {
                    treeNode_t *old = node->right;
                    free(node->left);

                    *node = *old;
                    free(old);
                }
                else if (node->right->type == NUM && node->right->data.val == 1)
                {
                    treeNode_t *old = node->left;
                    free(node->right);

                    *node = *old;
                    free(old);
                }
                else if (node->left->type == NUM && node->left->data.val == -1)
                {
                    free(node->left);
                    node->left = NULL;

                    node->type = OP;
                    node->data.op = UNARY_MINUS;
                }
                else if (node->right->type == NUM && node->right->data.val == -1)
                {
                    free(node->right);
                    node->right = node->left;
                    node->left = NULL;

                    node->type = OP;
                    node->data.op = UNARY_MINUS;
                }

                break;

            case DIV:

                if (node->right->type == NUM && node->right->data.val == 1)
                {
                    treeNode_t *old = node->left;
                    free(node->right);

                    *node = *old;
                    free(old);
                }
                else if (node->left->type == NUM && node->left->data.val == 0)
                {
                    deleteNode(node->left);
                    deleteNode(node->right);

                    node->left = NULL;
                    node->right = NULL;

                    node->type = NUM;
                    node->data.val = 0;
                }

                break;

            case EXP:

                if (node->right->type == NUM && node->right->data.val == 1)
                {
                    treeNode_t *old = node->left;
                    free(node->right);

                    *node = *old;
                    free(old);
                }
                else if (node->right->type == NUM && node->right->data.val == 0)
                {
                    deleteNode(node->left);
                    deleteNode(node->right);

                    node->left  = NULL;
                    node->right = NULL;

                    node->type = NUM;
                    node->data.val = 1;
                }

                break;

            default:

                break;
        }
    }

    return node;
}

uint64_t recountHash(treeNode_t *node, uint64_t *hash)
{
    if (node == NULL) return 0;

    recountHash(node->left, hash);
    recountHash(node->right, hash);

    for (uint8_t i = 0; i < sizeof(treeNode_t); i++)
    {
        *hash = (*hash << 5) + *hash + ((uint8_t*)node)[i];
    }

    return *hash;
}

void texDumpInit(void)
{
    fileOpening(&texFile, "logs/texDump.tex", "a");

    fprintf(texFile,
            "\\documentclass[12pt]{article}\n"
            "\\usepackage[utf8]{inputenc}\n"
            "\\usepackage[T2A]{fontenc}\n"
            "\\usepackage[russian]{babel}\n"
            "\\usepackage{amsmath, amssymb}\n"
            "\\begin{document}\n"
           );

    return;
}

void texPlayfulDump(treeNode_t *node)
{
    int value = getRandomValue(sizeof(funnyPhrases) / sizeof(funnyPhrases[0]));
    fprintf(texFile, "%s", funnyPhrases[value]);

    fprintf(texFile, "\n\\[\n");
    texNodeDump(node, texFile, -1);
    fprintf(texFile, "\n\\]\n");

    return;
}

void finalJoke(treeNode_t *node)
{
    fprintf(texFile, "Проведя элементарные упрощения, получим:");
    fprintf(texFile, "\n\\[\n");
    texNodeDump(node, texFile, -1);
    fprintf(texFile, "\n\\]\n");

    return;
}

void texDumpClose(void)
{
    fprintf(texFile, "\n\\end{document}");
    closeFile(&texFile);

    return;
}

int getRandomValue(int value)
{
    return rand() % value;
}

int determinePriority(differentiatorOperations_t operation)
{
    switch (operation)
    {
        case ADD:
        case SUB:  return 1;
        case MUL:
        case DIV:
        case SQRT: return 2;
        case EXP:  return 4;
        case SIN:
        case COS:
        case TAN:
        case COT:
        case ARCSIN:
        case ARCCOS:
        case ARCTAN:
        case ARCCOT:
        case SINH:
        case COSH:
        case TANH:
        case COTH:
        case LN:  return 3;

        default:  return -1;
    }

    return -1;
}

void texNodeDump(treeNode_t *node, FILE *filePointer, int priority)
{
    switch (node->type)
    {
        case NUM:

            if (node->data.val < 0)
            {
                fprintf(filePointer, "(" TREE_SPEC ")", node->data.val);
            }
            else
            {
                fprintf(filePointer, TREE_SPEC, node->data.val);
            }
            break;

        case VAR:

            fprintf(filePointer, "%c", node->data.var);
            break;

        case OP:
            {
                int curPriority = determinePriority(node->data.op);
                if (curPriority > 0 && curPriority < priority)
                {
                    fprintf(texFile, "(");
                    texInfixOperationPrint(node, filePointer, node->data.op);
                    fprintf(texFile, ")");
                }
                else
                {
                    texInfixOperationPrint(node, filePointer, node->data.op);
                }
            }

            break;

        default:

            break;
    }

    return;
}

void texInfixOperationPrint(treeNode_t *node, FILE *filePointer, differentiatorOperations_t operation)
{
    int priority = determinePriority(operation);

    switch (operation)
    {
        case ADD:

            if (node->left) texNodeDump(node->left, filePointer, priority);
            fprintf(filePointer, "+");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            break;

        case SUB:

            if (node->left) texNodeDump(node->left, filePointer, priority);
            fprintf(filePointer, "-");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            break;

        case MUL:

            fprintf(filePointer, "{");
            if (node->left) texNodeDump(node->left, filePointer, priority);
            fprintf(filePointer, "}\\cdot{");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, "}");
            break;

        case EXP:

            if (node->left) texNodeDump(node->left, filePointer, priority);
            fprintf(filePointer, "^{");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, "}");
            break;

        default:

            texPrefixOperationPrint(node, filePointer, operation, priority);
            break;
    }

    return;
}

void texPrefixOperationPrint(treeNode_t *node, FILE *filePointer, differentiatorOperations_t operation, int priority)
{
    switch (operation)
    {
        case DIV:

            fprintf(filePointer, "\\frac{");
            if (node->left) texNodeDump(node->left, filePointer, priority);
            fprintf(filePointer, "}{");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, "}");
            break;

        case SQRT:

            fprintf(filePointer, "\\sqrt{");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, "}");
            break;


        case UNARY_MINUS:

            fprintf(filePointer, "(-{");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, "})");
            break;

        case DIFF:

            fprintf(filePointer, "(");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, ")'");
            break;

        default:

            operationPrint(filePointer, operation);
            fprintf(filePointer, "{");
            if (node->right) texNodeDump(node->right, filePointer, priority);
            fprintf(filePointer, "}");
            break;
    }

    return;
}
