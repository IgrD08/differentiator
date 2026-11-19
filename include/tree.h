#ifndef TREE_H
#define TREE_H

typedef double treeElem_t;
#define TREE_SPEC "%lg"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "logger.h"
#include "fileUtility.h"

struct treeNode_t
{
    treeElem_t data;
    treeNode_t *left;
    treeNode_t *right;
    treeNode_t *parent;

};

treeNode_t *createNode  (treeNode_t *parent, treeElem_t value);
treeNode_t *addToLeft   (treeNode_t *parent, treeElem_t value);
treeNode_t *addToRight  (treeNode_t *parent, treeElem_t value);

treeNode_t *nodeGoUp    (treeNode_t *node);
treeNode_t *nodeGoLeft  (treeNode_t *node);
treeNode_t *nodeGoRight (treeNode_t *node);

void deleteNode         (treeNode_t *node);
void destroyTree        (treeNode_t *root);

treeNode_t *treePrint   (treeNode_t *root, const char *fileName);
void treeDump           (treeNode_t *node);

#endif // TREE_H
