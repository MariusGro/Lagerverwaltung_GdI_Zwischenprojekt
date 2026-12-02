#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include "cli.h"

#ifdef _WIN32
#include <windows.h>
/* Fehlt in aelteren Windows-SDKs */
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

/* ANSI-Farbcodes, nur in diesem Modul genutzt */
#define COLOR_RESET "\x1b[0m"
#define COLOR_BOLD "\x1b[1m"
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_CYAN "\x1b[36m"
#define COLOR_GRAY "\x1b[90m"

#define MENU_EXIT 0
#define MENU_ADD_PART 1
#define MENU_LIST_PARTS 2
#define MENU_FIND_PART 3
#define MENU_CHANGE_STOCK 4

/* Platz fuer eine Zahleneingabe inkl. Vorzeichen, Zeilenumbruch und '\0' */
#define NUMBER_INPUT_SIZE 32

/* ---------- Ausgabe ---------- */

/* Die Windows-Konsole zeigt ANSI-Farbcodes erst an, wenn man sie freischaltet.
   Unter macOS/Linux funktionieren sie ohne weiteres. */
static void enableColors(void)
{
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode))
    {
        SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

static void printBanner(void)
{
    printf(COLOR_BLUE COLOR_BOLD
           "========================================\n"
           "   MechaTech GmbH - Ersatzteilverwaltung\n"
           "========================================\n" COLOR_RESET);
    printf(COLOR_GRAY "Mockup: Daten werden beim Beenden verworfen." COLOR_RESET "\n");
}

static void printMenuEntry(int number, const char *text)
{
    printf("  " COLOR_BOLD COLOR_CYAN "[%d]" COLOR_RESET " %s\n", number, text);
}

static void showMenu(void)
{
    printf("\n" COLOR_BLUE "+------------- Hauptmenue -------------+" COLOR_RESET "\n");
    printMenuEntry(MENU_ADD_PART, "Teil hinzufuegen");
    printMenuEntry(MENU_LIST_PARTS, "Alle Teile anzeigen");
    printMenuEntry(MENU_FIND_PART, "Teil suchen");
    printMenuEntry(MENU_CHANGE_STOCK, "Bestand aendern");
    printMenuEntry(MENU_EXIT, "Beenden");
    printf(COLOR_BLUE "+--------------------------------------+" COLOR_RESET "\n");
}

static void printSectionTitle(const char *title)
{
    printf("\n" COLOR_BOLD COLOR_CYAN ">> %s" COLOR_RESET "\n", title);
}

static void printSuccess(const char *message)
{
    printf(COLOR_GREEN COLOR_BOLD "[OK] " COLOR_RESET COLOR_GREEN "%s" COLOR_RESET "\n", message);
}

static void printError(const char *message)
{
    printf(COLOR_RED COLOR_BOLD "[FEHLER] " COLOR_RESET COLOR_RED "%s" COLOR_RESET "\n", message);
}

static void printPartNotFound(int partNumber)
{
    printf(COLOR_YELLOW "Kein Teil mit der Nummer %04d gefunden." COLOR_RESET "\n", partNumber);
}

/* Die Lagerlogik meldet Fehler nur per Rueckgabewert, die Texte stehen hier in der Oberflaeche */
static void printResultMessage(int result)
{
    switch (result)
    {
    case RESULT_OK:
        printSuccess("Erfolgreich gespeichert.");
        break;
    case ERROR_WAREHOUSE_FULL:
        printError("Das Lager ist voll.");
        break;
    case ERROR_DUPLICATE:
        printError("Diese Teilenummer gibt es bereits.");
        break;
    case ERROR_NEGATIVE_STOCK:
        printError("Der Bestand darf nicht negativ werden.");
        break;
    default:
        printError("Unbekannter Fehler.");
        break;
    }
}

/* ---------- Eingabe ---------- */

/* Liest den Rest der aktuellen Zeile weg, damit er nicht in der naechsten Eingabe landet */
static void discardRestOfLine(void)
{
    int character;
    do
    {
        character = getchar();
    } while (character != '\n' && character != EOF);
}

static void printPrompt(const char *prompt)
{
    printf(COLOR_BOLD "%s" COLOR_RESET, prompt);
    fflush(stdout); /* Aufforderung sofort zeigen, sie endet ohne Zeilenumbruch */
}

/* Ganze Zeile mit fgets lesen statt scanf("%d"): So bleibt bei Fehleingaben
   nichts im Puffer haengen, und "12abc" wird abgelehnt statt als 12 gelesen.
   Bei Eingabe-Ende (Strg+D / Strg+Z) kommt 0 zurueck, im Menue heisst das Beenden. */
static int readInt(const char *prompt)
{
    char input[NUMBER_INPUT_SIZE];

    while (1)
    {
        printPrompt(prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            return 0;
        }

        /* Kein Zeilenumbruch im Puffer: Die Eingabe war laenger als der Puffer */
        if (strchr(input, '\n') == NULL)
        {
            discardRestOfLine();
            printError("Eingabe zu lang.");
            continue;
        }

        char *end;
        errno = 0;
        long value = strtol(input, &end, 10);
        int hasDigits = (end != input); /* vor dem Ueberspringen pruefen, sonst gilt "" als 0 */

        /* Nach der Zahl duerfen nur noch Leerzeichen bzw. der Zeilenumbruch folgen */
        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (!hasDigits || *end != '\0')
        {
            printError("Bitte eine ganze Zahl eingeben.");
        }
        else if (errno == ERANGE || value < INT_MIN || value > INT_MAX)
        {
            printError("Die Zahl ist zu gross.");
        }
        else
        {
            return (int)value;
        }
    }
}

/* Fragt erneut, wenn die Eingabe leer oder zu lang ist, statt still abzuschneiden.
   Rueckgabe 0 bei Eingabe-Ende, sonst 1. */
static int readText(const char *prompt, char *target, int maxLength)
{
    while (1)
    {
        printPrompt(prompt);

        if (fgets(target, maxLength, stdin) == NULL)
        {
            target[0] = '\0';
            return 0;
        }

        char *newline = strchr(target, '\n');
        if (newline != NULL)
        {
            *newline = '\0';
        }
        else
        {
            /* Puffer genau voll: zu lang nur, wenn nach dem letzten Zeichen noch mehr kommt */
            int next = getchar();
            if (next != '\n' && next != EOF)
            {
                discardRestOfLine();
                char message[64];
                snprintf(message, sizeof(message), "Zu lang, hoechstens %d Zeichen.", maxLength - 1);
                printError(message);
                continue;
            }
        }

        if (target[0] == '\0')
        {
            printError("Die Eingabe darf nicht leer sein.");
            continue;
        }

        return 1;
    }
}

/* ---------- Menuepunkte ---------- */

static void handleAddPart(Warehouse *warehouse)
{
    SparePart part;

    printSectionTitle("Teil hinzufuegen");
    part.partNumber = readInt("Teilenummer: ");
    if (part.partNumber <= 0)
    {
        printError("Die Teilenummer muss groesser als 0 sein.");
        return;
    }

    if (!readText("Bezeichnung: ", part.name, MAX_NAME_LENGTH))
    {
        return;
    }

    part.stock = readInt("Lagerbestand: ");
    if (part.stock < 0)
    {
        printError("Der Bestand darf nicht negativ sein.");
        return;
    }

    int result = addPart(warehouse, part);
    printResultMessage(result);
    if (result == RESULT_OK)
    {
        printPart(&part);
    }
}

static void handleFindPart(Warehouse *warehouse)
{
    printSectionTitle("Teil suchen");
    int partNumber = readInt("Teilenummer: ");
    const SparePart *part = findPart(warehouse, partNumber);

    if (part == NULL)
    {
        printPartNotFound(partNumber);
        return;
    }

    printPart(part);
}

static void handleChangeStock(Warehouse *warehouse)
{
    printSectionTitle("Bestand aendern");
    int partNumber = readInt("Teilenummer: ");
    SparePart *part = findPart(warehouse, partNumber);

    if (part == NULL)
    {
        printPartNotFound(partNumber);
        return;
    }

    printPart(part);
    int delta = readInt("Aenderung (z. B. 10 fuer Zugang, -3 fuer Abgang): ");
    int result = changeStock(part, delta);
    printResultMessage(result);
    if (result == RESULT_OK)
    {
        printPart(part);
    }
}

/* ---------- Einstieg ---------- */

void runCli(Warehouse *warehouse)
{
    enableColors();
    printBanner();

    int choice;
    do
    {
        showMenu();
        choice = readInt("Auswahl: ");

        switch (choice)
        {
        case MENU_ADD_PART:
            handleAddPart(warehouse);
            break;
        case MENU_LIST_PARTS:
            printSectionTitle("Alle Teile (sortiert nach Teilenummer)");
            printWarehouse(warehouse);
            break;
        case MENU_FIND_PART:
            handleFindPart(warehouse);
            break;
        case MENU_CHANGE_STOCK:
            handleChangeStock(warehouse);
            break;
        case MENU_EXIT:
            printf(COLOR_GRAY "Programm beendet. Alle Daten werden verworfen." COLOR_RESET "\n");
            break;
        default:
            printError("Ungueltige Auswahl.");
            break;
        }
    } while (choice != MENU_EXIT);
}
