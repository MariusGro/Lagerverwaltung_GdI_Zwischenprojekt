#include <stdio.h>
#include <stdlib.h>
#include "sparePart.h"

int main(void)
{
    /* static, weil das Lager mit 100 Teilen fuer den Stack recht gross ist */
     Warehouse warehouse;
    initWarehouse(&warehouse);

    SparePart testPart = {.partNumber = 42, .name = "Unterlegscheibe 8,4", .stock = 100};
    int result = addPart(&warehouse, testPart);

    /* printPart gibt es noch nicht, deshalb hier direkt ausgeben */
    printf("addPart: %s\n", result == RESULT_OK ? "OK" : "Fehler");
    printf("Teile im Lager: %d\n", warehouse.count);
    printf("Nr. %04d | %s | Bestand %d\n",
           warehouse.parts[0].partNumber, warehouse.parts[0].name, warehouse.parts[0].stock);

    return EXIT_SUCCESS;
}
