#include "../include/tree.h"
#include "../include/differentiator.h"
#include "../include/DSL.h"

int main(int argc, char *argv[])
{
    srand((unsigned int)time(NULL));

    if (argc < 2)
    {
        return 1;
    }

    if (fileOpening(&logFile, "logs/logger.htm", "w") == 1)
    {
        return 1;
    }

    texDumpInit();
    fprintf(logFile, "<pre>\n");

    // treeNode_t *root = loadTree("sex.txt");
    treeNode_t *root = getG(argv[1]);
    treeNode_t *newRoot = differentiate(root, 'x');

    optimize(newRoot);
    finalJoke(newRoot);

    treeDump(root);
    treeDump(newRoot);

    destroyTree(root);
    destroyTree(newRoot);

    closeFile(&logFile);
    texDumpClose();

    return 0;
}
