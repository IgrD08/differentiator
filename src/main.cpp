#include "../include/tree.h"
#include "../include/DSL.h"

int main()
{
    if (fileOpening(&logFile, "logs/logger.htm", "w") == 1)
    {
        return 1;
    }

    fprintf(logFile, "<pre>\n");

    treeNode_t *root = loadTree("sex.txt");
    treeNode_t *newRoot = differentiate(root, 'x');

    optimize(newRoot);
    secondOptimize(newRoot);

    treeDump(root);
    treeDump(newRoot);

    destroyTree(root);
    destroyTree(newRoot);

    closeFile(&logFile);

    return 0;
}
