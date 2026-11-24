#ifndef DSL_H
#define DSL_H

#include "tree.h"

#define _NUM(X) createNode(NUM, {.val = X}, NULL, NULL)
#define _VAR(X) createNode(VAR, {.var = X}, NULL, NULL)

#define _ADD(X, Y) createNode(OP, {.op = ADD}, X, Y)
#define _SUB(X, Y) createNode(OP, {.op = SUB}, X, Y)
#define _MUL(X, Y) createNode(OP, {.op = MUL}, X, Y)
#define _DIV(X, Y) createNode(OP, {.op = DIV}, X, Y)
#define _EXP(X, Y) createNode(OP, {.op = EXP}, X, Y)
#define _SIN(X) createNode(OP, {.op = SIN}, NULL, X)
#define _COS(X) createNode(OP, {.op = COS}, NULL, X)
#define _TAN(X) createNode(OP, {.op = TAN}, NULL, X)
#define _LN(X) createNode(OP, {.op = LN}, NULL, X)

#define _DL(X) differentiate(X->left, 'x')
#define _DR(X) differentiate(X->right, 'x')

#define _CL(X) copyTree(X->left)
#define _CR(X) copyTree(X->right)

#endif // DSL_H
