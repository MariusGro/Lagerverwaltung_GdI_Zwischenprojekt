#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    const int itemId;
    char info[100];
} Item;

int main()
{
    Item myFirstItem = {.itemId = 67, .info = "Dies ist ein Test"};
    printf("Hello, world!\n");
    printf("Bauteilnummer: %d, Beschreibung: %s\n", myFirstItem.itemId, myFirstItem.info);
    return EXIT_SUCCESS;
}