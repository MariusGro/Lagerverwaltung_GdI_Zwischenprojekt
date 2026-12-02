#include <stdio.h>
#include <stdlib.h>
#include "sparePart.h"

int main(void)
{
    Warehouse warehouse;
    initWarehouse(&warehouse);
    loadTestData(&warehouse);

    /* printWarehouse gibt es noch nicht, deshalb hier per Schleife */
    printf("Teile im Lager: %d\n", warehouse.count);
    for (int i = 0; i < warehouse.count; i++)
    {
        printPart(&warehouse.parts[i]);
    }

    return EXIT_SUCCESS;
}
