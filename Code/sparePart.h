#ifndef SPARE_PART_H
#define SPARE_PART_H

#define MAX_NAME_LENGTH 50
#define MAX_PARTS 100

typedef struct
{
    int partNumber;
    char name[MAX_NAME_LENGTH];
    int stock;
} SparePart;

/* Immer aufsteigend nach Teilenummer sortiert */
typedef struct
{
    SparePart parts[MAX_PARTS];
    int count;
} Warehouse;

/* Rueckgabewerte */
#define RESULT_OK 0
#define ERROR_WAREHOUSE_FULL 1
#define ERROR_DUPLICATE 2
#define ERROR_NEGATIVE_STOCK 3

/* Ab diesem Bestand wird ein Teil nicht mehr als knapp markiert */
#define LOW_STOCK_LIMIT 10

void printTableHeader(void);
void printPart(const SparePart *part);
void printTableFooter(void);
int changeStock(SparePart *part, int delta);

void initWarehouse(Warehouse *warehouse); // Marius
int addPart(Warehouse *warehouse, SparePart part); // Lewin
SparePart *findPart(Warehouse *warehouse, int partNumber);
void printWarehouse(const Warehouse *warehouse);

void loadTestData(Warehouse *warehouse); // Marius

#endif
