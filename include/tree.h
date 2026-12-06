#ifndef TREE_H
#define TREE_H

typedef double treeElem_t;
#define TREE_SPEC "%lg"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <cstdint>
#include <time.h>
#include "logger.h"
#include "fileUtility.h"

enum differentiatorNodeTypes_t
{
    NUM = 0,
    VAR = 1,
    OP  = 2
};

enum differentiatorOperations_t
{
    ADD         = 0,
    SUB         = 1,
    MUL         = 2,
    DIV         = 3,
    EXP         = 4,
    SIN         = 5,
    COS         = 6,
    TAN         = 7,
    COT         = 8,
    ARCSIN      = 9,
    ARCCOS      = 10,
    ARCTAN      = 11,
    ARCCOT      = 12,
    SINH        = 13,
    COSH        = 14,
    TANH        = 15,
    COTH        = 16,
    LN          = 17,
    SQRT        = 18,
    UNARY_MINUS = 19,
    DIFF        = 20
};

union nodeData_t
{
    treeElem_t val;
    char var;
    differentiatorOperations_t op;
};

struct treeNode_t
{
    differentiatorNodeTypes_t type;
    nodeData_t                data;
    treeNode_t                *left;
    treeNode_t                *right;
};

treeNode_t *differentiate(treeNode_t *node, const char differentiationVariable);
treeNode_t *copyTree(treeNode_t *node);
treeNode_t *constantOptimization(treeNode_t *node);
treeNode_t *neutralElementOptimization(treeNode_t *node);
treeNode_t *optimize(treeNode_t *node);
uint64_t   recountHash(treeNode_t *node, uint64_t *hash);

// treeNode_t *loadTree    (const char *fileName);
treeNode_t *createNode  (differentiatorNodeTypes_t type, nodeData_t data, treeNode_t *left, treeNode_t *right);

void deleteNode         (treeNode_t *node);
void destroyTree        (treeNode_t *root);

treeNode_t *treePrint   (treeNode_t *root, const char *fileName);
void treeDump           (treeNode_t *node);

void texDumpInit        (void);
void texPlayfulDump     (treeNode_t *node);
void finalJoke          (treeNode_t *node);
void texDumpClose       (void);

void operationPrint (FILE *filePointer, differentiatorOperations_t operation);

#endif // TREE_H
