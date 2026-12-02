#include <stddef.h> /* fuer NULL */
#include <stdio.h>
#include "sparePart.h"
#include "colors.h"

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

/* Fuellt das Lager mit Beispielteilen zum Ausprobieren (Start mit --testdata).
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

/* Namensspalte so breit wie die laengste erlaubte Bezeichnung (MAX_NAME_LENGTH - 1 = 49) */
#define NAME_COLUMN_WIDTH (MAX_NAME_LENGTH - 1)
#define TABLE_LINE "+--------+" "---------------------------------------------------" "+------------+"

/* Ausgabefunktionen: einzige Stellen in diesem Modul mit printf */

void printTableHeader(void)
{
    printf(COLOR_BLUE TABLE_LINE COLOR_RESET "\n");
    printf(COLOR_BLUE "|" COLOR_RESET COLOR_BOLD " %-6s " COLOR_RESET
           COLOR_BLUE "|" COLOR_RESET COLOR_BOLD " %-*s " COLOR_RESET
           COLOR_BLUE "|" COLOR_RESET COLOR_BOLD " %10s " COLOR_RESET
           COLOR_BLUE "|" COLOR_RESET "\n",
           "Nr.", NAME_COLUMN_WIDTH, "Bezeichnung", "Bestand");
    printf(COLOR_BLUE TABLE_LINE COLOR_RESET "\n");
}

void printTableFooter(void)
{
    printf(COLOR_BLUE TABLE_LINE COLOR_RESET "\n");
}

/* Bestand farbig: rot = leer, gelb = knapp, gruen = ausreichend.
   Die Farbcodes stehen ausserhalb der Feldbreite, damit die Spalten buendig bleiben. */
void printPart(const SparePart *part)
{
    const char *stockColor = COLOR_GREEN;
    if (part->stock == 0)
    {
        stockColor = COLOR_RED;
    }
    else if (part->stock < LOW_STOCK_LIMIT)
    {
        stockColor = COLOR_YELLOW;
    }

    printf(COLOR_BLUE "|" COLOR_RESET COLOR_CYAN " %04d   " COLOR_RESET
           COLOR_BLUE "|" COLOR_RESET " %-*s "
           COLOR_BLUE "|" COLOR_RESET "%s %10d " COLOR_RESET
           COLOR_BLUE "|" COLOR_RESET "\n",
           part->partNumber, NAME_COLUMN_WIDTH, part->name, stockColor, part->stock);
}

void printWarehouse(const Warehouse *warehouse)
{
    if (warehouse->count == 0)
    {
        printf(COLOR_YELLOW "Das Lager ist leer." COLOR_RESET "\n");
        return;
    }

    printTableHeader();
    for (int i = 0; i < warehouse->count; i++)
    {
        printPart(&warehouse->parts[i]);
    }
    printTableFooter();
    printf(COLOR_GRAY "%d von %d Plaetzen belegt  |  " COLOR_RESET
           COLOR_RED "rot" COLOR_GRAY " = leer, " COLOR_RESET
           COLOR_YELLOW "gelb" COLOR_GRAY " = unter %d Stueck" COLOR_RESET "\n",
           warehouse->count, MAX_PARTS, LOW_STOCK_LIMIT);
}
