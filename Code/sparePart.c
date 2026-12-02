#include <stddef.h> /* fuer NULL */
#include <stdio.h>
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

/* Binaersuche: funktioniert nur, weil addPart das Lager sortiert haelt.
   Liefert einen Zeiger auf das Teil (z. B. fuer changeStock) oder NULL. */
SparePart *findPart(Warehouse *warehouse, int partNumber)
{
    int left = 0;
    int right = warehouse->count - 1;

    while (left <= right)
    {
        /* So berechnet, damit left + right nicht ueberlaufen kann */
        int middle = left + (right - left) / 2;
        int middleNumber = warehouse->parts[middle].partNumber;

        if (middleNumber == partNumber)
        {
            return &warehouse->parts[middle];
        }

        if (middleNumber < partNumber)
        {
            left = middle + 1;
        }
        else
        {
            right = middle - 1;
        }
    }

    return NULL;
}

/* Zugang bei Lieferung (delta > 0) oder Abgang bei Entnahme (delta < 0).
   Wuerde der Bestand negativ, bleibt das Teil unveraendert. */
int changeStock(SparePart *part, int delta)
{
    if (part->stock + delta < 0)
    {
        return ERROR_NEGATIVE_STOCK;
    }

    part->stock += delta;
    return RESULT_OK;
}

/* Gibt ein Teil als eine Zeile aus. %04d, damit kurze Nummern mit fuehrenden Nullen
   erscheinen; die Namensspalte ist so breit wie die laengste erlaubte Bezeichnung. */
void printPart(const SparePart *part)
{
    printf("Nr. %04d | %-*s | Bestand %d\n",
           part->partNumber, MAX_NAME_LENGTH - 1, part->name, part->stock);
}

/* Gibt alle Teile aus. Keine Sortierung noetig, weil addPart das Lager sortiert haelt. */
void printWarehouse(const Warehouse *warehouse)
{
    if (warehouse->count == 0)
    {
        printf("Das Lager ist leer.\n");
        return;
    }

    printf("Teile im Lager: %d von %d\n", warehouse->count, MAX_PARTS);
    for (int i = 0; i < warehouse->count; i++)
    {
        printPart(&warehouse->parts[i]);
    }
}

/* Fuellt das Lager mit Beispielteilen zum Ausprobieren.
   Die Teile sind absichtlich unsortiert und enthalten ein Duplikat,
   damit Sortierung und Eindeutigkeitspruefung von addPart mitgetestet werden. */
void loadTestData(Warehouse *warehouse)
{
    const SparePart testParts[] = {
        {4711, "Zylinderschraube M8x30", 250},
        {1203, "Sechskantmutter M8", 500},
        {9001, "Kugellager 6204", 12},
        {42, "Unterlegscheibe 8,4", 1000}, /* fuehrende Nullen: Ausgabe als 0042 */
        {5520, "Keilriemen SPZ 1000", 8},
        {3100, "Dichtring 20x30x7", 40},
        {7777, "Hydraulikschlauch 1m", 5},
        {1203, "Doppelte Nummer", 1}, /* Duplikat: muss abgelehnt werden */
        {2500, "Passfeder 8x7x40", 60},
        {8350, "Zahnrad Z24 Modul 2", 3},
        {600, "Sicherungsring 20", 0}, /* Bestand 0 ist erlaubt */
    };
    const int testPartCount = sizeof(testParts) / sizeof(testParts[0]);

    for (int i = 0; i < testPartCount; i++)
    {
        /* Rueckgabewert bewusst ignoriert: Das Duplikat soll einfach nicht im Lager landen */
        addPart(warehouse, testParts[i]);
    }
}
