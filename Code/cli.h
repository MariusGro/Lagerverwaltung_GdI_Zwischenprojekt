#ifndef CLI_H
#define CLI_H

#include "sparePart.h"

/* Startet das Menue und laeuft, bis der Nutzer "Beenden" waehlt.
   Die CLI nutzt nur die Funktionen aus sparePart.h, die Lagerlogik weiss nichts von ihr. */
void runCli(Warehouse *warehouse);

#endif
