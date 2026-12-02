#include <stdlib.h>
#include <string.h>
#include "sparePart.h"
#include "cli.h"

#define TEST_DATA_ARGUMENT "--testdata"

/* Prueft, ob ein bestimmter Kommandozeilenparameter uebergeben wurde */
static int hasArgument(int argc, char *argv[], const char *argument)
{
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], argument) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char *argv[])
{
    Warehouse warehouse;
    initWarehouse(&warehouse);

    /* Ohne Parameter startet das Lager leer, mit --testdata gefuellt */
    if (hasArgument(argc, argv, TEST_DATA_ARGUMENT))
    {
        loadTestData(&warehouse);
    }

    runCli(&warehouse);

    return EXIT_SUCCESS;
}
