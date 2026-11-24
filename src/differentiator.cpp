#include "../include/tree.h"
#include "../include/differentiator.h"
#include "../include/DSL.h"

static treeNode_t *loadNode(char *treeBuffer, int *index);
static treeNode_t *createNodeWithCorrectType(char *string, treeNode_t *left, treeNode_t *right);

treeNode_t *loadTree(const char *fileName)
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

    int index = 0;
    treeNode_t *root = NULL;
    if ((root = loadNode(treeBuffer, &index)) == NULL)
    {
        fprintf(stderr, "ERROR: can't load node:\n");

        return NULL;
    }

    free(treeBuffer);

    return root;
}

treeNode_t *loadNode(char *treeBuffer, int *index)
{
    if (treeBuffer[*index] == '\0')
    {
        return NULL;
    }

    if (treeBuffer[*index] != '(')
    {
        return NULL;
    }

    (*index)++;

    char string[257] = {};

    treeNode_t *left  = NULL;
    treeNode_t *right = NULL;

    if (treeBuffer[*index] == '(')
    {
        left = loadNode(treeBuffer, index);
    }

    if (sscanf(&treeBuffer[*index], "%256[^()]", string) < 0)
    {
        fprintf(stderr, "ERROR: incorrect reading from buffer\n");

        return NULL;
    }

    *index += (int)strlen(string);

    if (treeBuffer[*index] == '(')
    {
        right = loadNode(treeBuffer, index);
    }

    if (treeBuffer[*index] == ')')
    {
        (*index)++;
    }

    return createNodeWithCorrectType(string, left, right);
}

treeNode_t *createNodeWithCorrectType(char *string, treeNode_t *left, treeNode_t *right)
{
    char *endPointer = NULL;
    treeElem_t value = strtod(string, &endPointer);

    if (endPointer != string && *endPointer == '\0')
    {
        return _NUM(value);
    }

    if (strcmp(string, "+")   == 0) return _ADD(left, right);//TODO add switch
    if (strcmp(string, "-")   == 0) return _SUB(left, right);
    if (strcmp(string, "*")   == 0) return _MUL(left, right);
    if (strcmp(string, "/")   == 0) return _DIV(left, right);
    if (strcmp(string, "^")   == 0) return _EXP(left, right);
    if (strcmp(string, "sin") == 0) return _SIN(      right);
    if (strcmp(string, "cos") == 0) return _COS(      right);
    if (strcmp(string, "tan") == 0) return _TAN(      right);
    if (strcmp(string, "ln")  == 0) return _LN(      right);

    return _VAR('x');
}


treeNode_t *differentiate(treeNode_t *node, const char differentiationVariable)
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

                    break;

                case SUB:

                    return _SUB(_DL(node), _DR(node));

                    break;

                case MUL:

                    return _ADD(_MUL(_DL(node), _CR(node)) , _MUL(_CL(node), _DR(node)));

                    break;

                case DIV:

                    return _DIV(_ADD(_MUL(_DL(node), _CR(node)) , _MUL(_CL(node), _DR(node))), _EXP(_CR(node), _NUM(2)));

                    break;

                case EXP:

                    return _MUL(_EXP(_CL(node), _CR(node)), _ADD(_DIV(_MUL(_DL(node), _CR(node)), _CL(node)), _MUL(_LN(_CL(node)), _DR(node))));

                    break;

                case SIN:

                    return _MUL(_COS(_CR(node)), _DR(node));

                    break;

                case COS:

                    return _MUL(_SIN(_CR(node)), _MUL(_NUM(-1), _DR(node)));

                    break;

                case TAN:

                    return _MUL(_DR(node), _DIV(_NUM(1), _EXP(_COS(_CR(node)), _NUM(2))));

                    break;

                case LN:

                    return _MUL(_DIV(_NUM(1), _CR(node)), _DR(node));

                    break;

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
    if (node == NULL)
    {
        return NULL;
    }

    return createNode(node->type,  node->data,  copyTree(node->left), copyTree(node->right));
}

treeNode_t *optimize(treeNode_t *node)
{
    if (node == NULL) return NULL;

    if (node->left != NULL)  optimize(node->left);
    if (node->right != NULL) optimize(node->right);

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

            case DIV://TODO - dobavit proverku na nolik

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

            case LN:

                node->data.val = log(node->right->data.val);
                break;

            default:

                break;
        }

        free(node->right);
        node->right = NULL;
    }

    return node;
}

treeNode_t *secondOptimize(treeNode_t *node)
{
    if (node == NULL) return NULL;

    if (node->left != NULL)  secondOptimize(node->left);
    if (node->right != NULL) secondOptimize(node->right);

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

                if (node->left->type == NUM && node->left->data.val == 0)
                {
                    deleteNode(node->right);

                    node->type = NUM;
                    node->data.val = 0;
                }
                else if (node->right->type == NUM && node->right->data.val == 0)
                {
                    deleteNode(node->left);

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

                break;

            case DIV:

                if (node->left->type == NUM && node->left->data.val == 1)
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
                    node->type = NUM;
                    node->data.val = 1;

                    deleteNode(node->left);
                    free(node->right);
                }

                break;

            default:

                break;
        }
    }

    return node;
}
