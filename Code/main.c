#include <stdlib.h>
#include "sparePart.h"

int main(void)
{
    Warehouse warehouse;
    initWarehouse(&warehouse);
    loadTestData(&warehouse);

    printWarehouse(&warehouse);

    return EXIT_SUCCESS;
}
