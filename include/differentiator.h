#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include <math.h>

treeNode_t *getG(const char *string);
void syntaxError(const char *string, int *token, char expected);

#endif // DIFFERENTIATOR_H
