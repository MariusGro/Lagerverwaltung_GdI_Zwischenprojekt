#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sparePart.h"

/* Zaehlt fehlgeschlagene Pruefungen, damit am Ende eine Zusammenfassung moeglich ist */
static int failedChecks = 0;

/* Gibt eine Pruefung mit OK/FEHLER aus */
static void check(const char *description, int condition)
{
    printf("  [%s] %s\n", condition ? "OK" : "FEHLER", description);
    if (!condition)
    {
        failedChecks++;
    }
}

/* Hilfsfunktion: Teil mit Nummer anlegen, Name und Bestand sind fuer die Tests egal */
static SparePart makePart(int partNumber)
{
    SparePart part = {.partNumber = partNumber, .name = "Testteil", .stock = 0};
    return part;
}

/* Prueft, ob das Lager aufsteigend nach Teilenummer sortiert ist */
static int isSorted(const Warehouse *warehouse)
{
    for (int i = 1; i < warehouse->count; i++)
    {
        if (warehouse->parts[i - 1].partNumber >= warehouse->parts[i].partNumber)
        {
            return 0;
        }
    }
    return 1;
}

static void testInitWarehouse(void)
{
    printf("initWarehouse\n");
    Warehouse warehouse;
    warehouse.count = 99; /* absichtlich "Muell", damit init etwas zu tun hat */
    initWarehouse(&warehouse);
    check("Lager ist danach leer", warehouse.count == 0);
}

static void testAddPart(void)
{
    printf("addPart\n");
    Warehouse warehouse;
    initWarehouse(&warehouse);

    check("Einzelnes Teil wird eingefuegt", addPart(&warehouse, makePart(42)) == RESULT_OK);
    check("Anzahl ist danach 1", warehouse.count == 1);

    check("Doppelte Nummer wird abgelehnt", addPart(&warehouse, makePart(42)) == ERROR_DUPLICATE);
    check("Anzahl bleibt bei Duplikat gleich", warehouse.count == 1);

    addPart(&warehouse, makePart(7));    /* vor 42 */
    addPart(&warehouse, makePart(1000)); /* ans Ende */
    addPart(&warehouse, makePart(500));  /* dazwischen */
    check("Unsortiert eingefuegt ergibt sortiertes Lager", isSorted(&warehouse));
    check("Reihenfolge 7, 42, 500, 1000",
          warehouse.parts[0].partNumber == 7 && warehouse.parts[1].partNumber == 42 &&
              warehouse.parts[2].partNumber == 500 && warehouse.parts[3].partNumber == 1000);

    Warehouse fullWarehouse;
    initWarehouse(&fullWarehouse);
    for (int i = 0; i < MAX_PARTS; i++)
    {
        addPart(&fullWarehouse, makePart(i * 2)); /* nur gerade Nummern */
    }
    check("Volles Lager hat MAX_PARTS Teile", fullWarehouse.count == MAX_PARTS);
    check("Volles Lager lehnt neues Teil ab", addPart(&fullWarehouse, makePart(1)) == ERROR_WAREHOUSE_FULL);
    check("Anzahl bleibt bei vollem Lager gleich", fullWarehouse.count == MAX_PARTS);
}

static void testFindPart(void)
{
    printf("findPart\n");
    Warehouse warehouse;
    initWarehouse(&warehouse);
    check("Leeres Lager liefert NULL", findPart(&warehouse, 42) == NULL);

    addPart(&warehouse, makePart(500));
    addPart(&warehouse, makePart(7));
    addPart(&warehouse, makePart(1000));
    addPart(&warehouse, makePart(42));

    SparePart *first = findPart(&warehouse, 7);
    SparePart *middle = findPart(&warehouse, 42);
    SparePart *last = findPart(&warehouse, 1000);
    check("Erstes Teil wird gefunden", first != NULL && first->partNumber == 7);
    check("Mittleres Teil wird gefunden", middle != NULL && middle->partNumber == 42);
    check("Letztes Teil wird gefunden", last != NULL && last->partNumber == 1000);

    check("Nummer kleiner als alle liefert NULL", findPart(&warehouse, 1) == NULL);
    check("Nummer dazwischen liefert NULL", findPart(&warehouse, 100) == NULL);
    check("Nummer groesser als alle liefert NULL", findPart(&warehouse, 9999) == NULL);

    /* Der Zeiger zeigt ins Lager selbst, nicht auf eine Kopie (wichtig fuer changeStock) */
    middle->stock = 25;
    check("Aenderung ueber Zeiger wirkt im Lager", warehouse.parts[1].stock == 25);
}

static void testLoadTestData(void)
{
    printf("loadTestData\n");
    Warehouse warehouse;
    initWarehouse(&warehouse);
    loadTestData(&warehouse);

    check("10 Teile geladen (Duplikat abgelehnt)", warehouse.count == 10);
    check("Lager ist sortiert", isSorted(&warehouse));

    const SparePart *nut = findPart(&warehouse, 1203);
    check("Bei 1203 ist das erste Teil geblieben",
          nut != NULL && strcmp(nut->name, "Sechskantmutter M8") == 0);

    /* printWarehouse gibt es noch nicht, deshalb hier direkt ausgeben */
    printf("\n  Inhalt nach loadTestData:\n");
    for (int i = 0; i < warehouse.count; i++)
    {
        printf("  Nr. %04d | %-25s | Bestand %d\n",
               warehouse.parts[i].partNumber, warehouse.parts[i].name, warehouse.parts[i].stock);
    }
}

int main(void)
{
    testInitWarehouse();
    testAddPart();
    testFindPart();
    testLoadTestData();

    if (failedChecks == 0)
    {
        printf("\nAlle Tests bestanden.\n");
        return EXIT_SUCCESS;
    }

    printf("\n%d Test(s) fehlgeschlagen.\n", failedChecks);
    return EXIT_FAILURE;
}
