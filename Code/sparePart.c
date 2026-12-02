#include "sparePart.h"

/* Ein leeres Lager ist trivial sortiert, die Invariante gilt also von Anfang an.
   Das Array selbst muss nicht geleert werden, weil nur parts[0..count-1] gueltig ist. */
void initWarehouse(Warehouse *warehouse)
{
    warehouse->count = 0;
}

/* Fuegt das Teil so ein, dass das Lager nach Teilenummer sortiert bleibt.
   Dadurch braucht es spaeter keine eigene Sortierfunktion. */
int addPart(Warehouse *warehouse, SparePart part)
{
    int position = 0;

    /* Erste Stelle suchen, deren Teilenummer nicht kleiner ist */
    while (position < warehouse->count && warehouse->parts[position].partNumber < part.partNumber)
    {
        position++;
    }

    /* Wegen der Sortierung kann ein Duplikat nur genau an dieser Stelle stehen */
    if (position < warehouse->count && warehouse->parts[position].partNumber == part.partNumber)
    {
        return ERROR_DUPLICATE;
    }

    if (warehouse->count >= MAX_PARTS)
    {
        return ERROR_WAREHOUSE_FULL;
    }

    /* Von hinten verschieben, damit nichts ueberschrieben wird */
    for (int i = warehouse->count; i > position; i--)
    {
        warehouse->parts[i] = warehouse->parts[i - 1];
    }

    warehouse->parts[position] = part;
    warehouse->count++;
    return RESULT_OK;
}
