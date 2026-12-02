# Zwischenprojekt: Ersatzteilverwaltung MechaTech GmbH

Stand: 02.12.2026, 09:15 Uhr. Dieses Dokument hält Anforderungen, Designentscheidungen und den Umsetzungsplan fest. Es enthält bewusst keinen Code, nur den Plan.

---

## 1. Anforderungen des Kunden (MechaTech GmbH)

Ziel ist ein **Mockup** zum Ausprobieren der Bedienlogik. Keine dauerhafte Speicherung: Beim Beenden sind alle Daten weg.

| Nr. | Anforderung | Quelle in der Mail |
|-----|-------------|--------------------|
| K1 | Neue Ersatzteile eintragen: Teilenummer, Bezeichnung, Lagerbestand | "neue Ersatzteile eintragen" |
| K2 | Teilenummer ist eindeutig, meist vierstellig, wird vom Nutzer übernommen (nicht vom Programm vergeben) und nicht in aufsteigender Reihenfolge eingegeben | "eindeutig ... nicht zwingend in aufsteigender Reihenfolge" |
| K3 | Komplette Liste aller Teile anzeigen | "komplette Liste aller Teile" |
| K4 | Suche per Teilenummer, Anzeige der Infos zum Teil | "Teilenummer eingeben ... Infos dazu bekommen" |
| K5 | Lagerbestand ändern (Zugang bei Lieferung, Abgang bei Entnahme) | "Lagerbestand ändert sich ständig" |
| K6 | Liste sortiert nach Teilenummer ausgeben | "sortiert nach Teilenummer" |
| K7 | Mengengerüst: aktuell 30 bis 40 Teile, Tendenz steigend | "30 bis 40 ... wird mehr" |
| K8 | Nicht mehr als das Genannte, nicht zu kompliziert | "nichts Besonderes ... nicht zu kompliziert" |

**Explizit nicht gefordert:** Speicherung in Datei oder Datenbank (Entscheidung beim Kunden noch offen, daher wahrscheinlicher Kandidat für eine spätere Anforderungsänderung).

## 2. Rahmenbedingungen der Lehrveranstaltung

- Sprache C, Entwicklungsumgebung Visual Studio.
- Projekt auf **mehrere Dateien** aufteilen: `.h` mit Deklarationen (inkl. Include-Guard `#ifndef/#define/#endif`), `.c` mit Definitionen.
- **Kommandozeilenparameter (argc/argv)** einsetzen, um das Programm mit unterschiedlichem Verhalten zu starten.
- Mit einer **nachträglichen Anforderungsänderung** rechnen und dann die bestehende Struktur gezielt anpassen statt neu zu bauen.
- KI-generierten Code **kritisch prüfen** und korrigieren (Code-Review am eigenen Ergebnis).
- Clean-Code-Prinzipien:
  - Sprechende Namen, Kommentare erklären das Warum
  - DRY, eine Funktion = eine Aufgabe, KISS, YAGNI
  - Namenskonvention siehe 3.0
  - PoLP: `const` bei rein lesenden Pointer-Parametern
- **Abgabe Reflexion:** 2 bis 3 anonyme Statements zum KI-Einsatz in `reflexion-vorlage.md`.
- Lernziel ist nicht Vollständigkeit: Eine lauffähige Teillösung mit ehrlicher Reflexion zählt mehr.

---

## 3. Designentscheidungen der Gruppe

### 3.0 Code-Konventionen

- **Bezeichner auf Englisch** (Typen, Variablen, Funktionen, Konstanten, Dateinamen).
- **Kommentare auf Deutsch.**
- **camelCase** für Variablen, Funktionen und Dateinamen (`partNumber`, `addPart`, `sparePart.h`).
- Typnamen in PascalCase (`SparePart`, `Warehouse`), Konstanten GROSS mit Unterstrich (`MAX_PARTS`).

### 3.1 Datenstruktur Ersatzteil (`SparePart`)

| Feld | Typ | Entscheidung / Begründung |
|------|-----|---------------------------|
| `partNumber` | `int` | Eindeutiger Schlüssel. Ausgabe mit `%04d`, damit führende Nullen erscheinen. Keine harte Begrenzung auf 4 Stellen, da "meist vierstellig". |
| `name` | `char[MAX_NAME_LENGTH]` | Im Gruppenkonzept "Info" genannt, hier als Bezeichnung interpretiert (siehe offene Fragen). |
| `stock` | `int` | Lagerbestand. Kernanforderung K5. Darf nicht negativ werden. |

- **Teilenummer ist fest:** Es gibt keine Funktion, die sie nachträglich ändert. Das Feld wird **nicht** als `const int` deklariert, weil sonst Zuweisung und Verschieben ganzer Structs im Array (beim sortierten Einfügen) nicht mehr kompiliert.
- Einschränkung: Die Speicherung als `int` setzt voraus, dass "0123" und "123" dasselbe Teil sind. Falls nicht, wäre ein String nötig (siehe offene Fragen).

### 3.2 Datenstruktur Lager (`Warehouse`)

- Festes Array `parts` mit `MAX_PARTS = 100` Plätzen plus Zähler `count`, zusammengefasst in einem `struct Warehouse`. So wird ein Objekt übergeben statt zwei loser Werte.
- **Invariante: Das Array ist jederzeit aufsteigend nach Teilenummer sortiert.**
  - Beim Einfügen wird die Zielposition gesucht, die nachfolgenden Elemente werden um eins nach hinten verschoben, dann wird eingesetzt.
  - Dabei gleich die Eindeutigkeit prüfen: Steht an der gefundenen Position schon dieselbe Nummer, wird abgelehnt.
  - Vor dem Einfügen prüfen: `count < MAX_PARTS`.
- **Suche per Binärsuche** (eigene Implementierung oder `bsearch`). Korrekt, weil die Invariante die Sortierung garantiert.
- Folge: Die normale Ausgabe ist bereits sortiert. Damit ist K6 ohne eigene Sortierfunktion erfüllt. Die Eingabereihenfolge geht verloren, das ist laut Auftrag unkritisch.
- Bewertung der Grenze 100: Bei 30 bis 40 Teilen ausreichend, aber willkürlich. Eine Umstellung auf ein dynamisches Array (`realloc`) wäre ein möglicher späterer Schritt, ist aber aktuell YAGNI.

### 3.3 Testdaten

- Hartcodierte Beispielteile (ca. 10) in **unsortierter** Reihenfolge, damit das sortierte Einfügen tatsächlich getestet wird. Darunter mindestens eine Nummer mit führender Null und ein Duplikat-Versuch.
- Laden per Kommandozeilenparameter: `lager.exe --testdata` füllt das Lager beim Start, ohne Parameter startet es leer. Das deckt das argc/argv-Lernziel ab.
- In Visual Studio: Parameter unter Projekteigenschaften → Debugging → Befehlsargumente eintragen.

### 3.4 Trennung von Oberfläche und Logik

- Lager- und Teilefunktionen enthalten **kein** `printf`/`scanf` außer reinen Ausgabefunktionen. Fehler werden per Rückgabewert gemeldet, die Oberfläche entscheidet über die Meldung.
- Begründung: Eine spätere Änderung (z. B. Speicherung, neues Feld, andere Oberfläche) betrifft dann nur ein Modul.
- CLI: Menü mit nummerierten Einträgen, Tabellenausgabe mit fester Spaltenbreite (`%-20s`). Farbe (ANSI-Codes) ist Kür; unter Windows ggf. `SetConsoleMode(..., ENABLE_VIRTUAL_TERMINAL_PROCESSING)` nötig, selbst testen.
- Robuste Eingabe: Rückgabewert von `scanf` prüfen, Eingabepuffer leeren, Strings nur mit Längenbegrenzung einlesen (`fgets` oder `%49[^\n]`), niemals `scanf("%s")` ohne Breite.

---

## 4. Modulaufteilung und Funktionssignaturen

Signaturen sind Planungsstand, Namen können sich bei der Umsetzung noch ändern.

### `sparePart.h` – alle Teile- und Lagerfunktionen (eine Header-Datei)

Enthält die Typen `SparePart` und `Warehouse`, die Konstanten und alle Deklarationen. Bewusst nur eine Header-Datei, um es simpel zu halten. Definitionen in `sparePart.c` (Testdaten ggf. in `testData.c`).

Rückgabecodes als Konstanten, keine Magic Numbers: `RESULT_OK`, `ERROR_WAREHOUSE_FULL`, `ERROR_DUPLICATE`, `ERROR_NEGATIVE_STOCK`.

**Einzelnes Teil** (bekommt nur das eine Teil, nicht das ganze Lager):

| Signatur | Zweck |
|----------|-------|
| `void printPart(const SparePart *part);` | Eine Tabellenzeile ausgeben. Nur lesend, daher `const`. |
| `void printTableHeader(void);` / `void printTableFooter(void);` | Tabellenkopf bzw. untere Linie, damit auch ein einzelnes Teil als Tabelle erscheint. |
| `int changeStock(SparePart *part, int delta);` | Zu- (delta > 0) oder Abgang (delta < 0). Gibt `ERROR_NEGATIVE_STOCK` zurück, wenn der Bestand negativ würde. |

**Lager:**

| Signatur | Zweck |
|----------|-------|
| `void initWarehouse(Warehouse *warehouse);` | `count = 0` setzen. |
| `int addPart(Warehouse *warehouse, SparePart part);` | Sortiert einfügen. Rückgabe: `RESULT_OK`, `ERROR_WAREHOUSE_FULL` oder `ERROR_DUPLICATE`. |
| `SparePart *findPart(Warehouse *warehouse, int partNumber);` | Binärsuche. Liefert Zeiger auf das Teil oder `NULL`. Nicht `const`, weil der Zeiger anschließend für die Bestandsänderung genutzt wird. |
| `void printWarehouse(const Warehouse *warehouse);` | Tabellenkopf und alle Teile (automatisch sortiert). |

**Testdaten:**

| Signatur | Zweck |
|----------|-------|
| `void loadTestData(Warehouse *warehouse);` | Hartcodierte Teile über `addPart` einfügen (nicht direkt ins Array schreiben, damit Sortierung und Eindeutigkeit mitgetestet werden). |

### `ui.h / .c` – Oberfläche: Menü, Meldungen und Benutzereingaben

Alles, was der Nutzer sieht oder eingibt, außer der Teile-Tabelle. Hieß im ersten Plan `input.h/.c`, wurde umbenannt, weil das Modul auch Ausgaben enthält. Menünummern als Konstanten (`MENU_ADD_PART` usw.), damit Menü und `main` übereinstimmen.

| Signatur | Zweck |
|----------|-------|
| `void enableColors(void);` | ANSI-Farben unter Windows freischalten (`SetConsoleMode`). |
| `void printBanner(void);` | Programmkopf beim Start. |
| `void showMenu(void);` | Menüoptionen ausgeben. |
| `void printSectionTitle(const char *title);` | Überschrift einer Aktion (`>> Teil suchen`). |
| `void printSuccess(const char *message);` / `void printError(const char *message);` | Grüne bzw. rote Meldung. |
| `void printResultMessage(int result);` | Rückgabecode der Logik in eine Meldung übersetzen. |
| `int readInt(const char *prompt);` | Wiederholt fragen, bis eine gültige Zahl eingegeben wurde. |
| `void readText(const char *prompt, char *target, int maxLength);` | Begrenztes Einlesen eines Strings. |

### `main.c`

- argc/argv auswerten (`--testdata`).
- Menüschleife: Auswahl einlesen, passende `handle…`-Funktion aufrufen (`handleAddPart`, `handleFindPart`, `handleChangeStock`).
- Sonst keine Logik und keine eigenen Ausgabehilfen.

### `colors.h`

- Nur ANSI-Farbcodes als Konstanten, genutzt von `ui.c` und den Ausgabefunktionen in `sparePart.c`.

### Ablauf Bestandsänderung (Beispiel für das Zusammenspiel)

1. Nutzer gibt Teilenummer ein (`readInt`).
2. `findPart` liefert Zeiger oder `NULL`.
3. Bei Treffer: Menge einlesen, `changeStock(part, delta)` aufrufen.
4. Das Lager selbst wird dabei nicht verändert, nur das eine Teil.

---

## 5. Inkrementeller Umsetzungsplan

Nach jedem Schritt muss das Programm kompilieren und lauffähig sein. Nach jedem Schritt kurz testen und KI-Auffälligkeiten notieren (Abschnitt 8).

| Schritt | Inhalt | Test |
|---------|--------|------|
| 1 | Projekt anlegen, `sparePart.h/.c` mit struct (Teilenummer + Bezeichnung) und `printPart`. In `main` ein Teil hart anlegen und ausgeben. | Ausgabe mit führender Null korrekt (`%04d`)? |
| 2 | `Warehouse`, `initWarehouse`, `addPart` (zunächst ans Ende), `printWarehouse`. | Mehrere Teile anlegen und ausgeben. |
| 3 | `addPart` auf sortiertes Einfügen mit Eindeutigkeitsprüfung und Kapazitätsprüfung umbauen. | Unsortiert einfügen → sortierte Ausgabe. Duplikat wird abgelehnt. Vollständiges Lager meldet Fehler. |
| 4 | `loadTestData` und argc/argv in `main`. | Start mit und ohne `--testdata`. |
| 5 | `ui.h/.c` und Menüschleife (Hinzufügen, Liste anzeigen, Beenden). | Fehleingaben (Buchstaben statt Zahl, zu lange Bezeichnung) brechen nichts. |
| 6 | `findPart` (Binärsuche) und Menüpunkt "Teil suchen". | Erstes, letztes, mittleres, nicht vorhandenes Teil; leeres Lager. |
| 7 | Feld `stock` nutzen, `changeStock`, Menüpunkt "Bestand ändern". Testdaten und Ausgabe anpassen. | Zugang, Abgang, Abgang über Bestand hinaus wird abgelehnt. |
| 8 | Code-Review: Clean-Code-Prinzipien, `const`, Namen, YAGNI-Reste entfernen. | Erneut alle Tests. |
| 9 | Reflexion schreiben. | – |

Bei der angekündigten Anforderungsänderung: zuerst prüfen, welche Module betroffen sind, dann gezielt nur diese anpassen.

---

## 6. Bewusst weggelassen (YAGNI)

| Idee aus dem ersten Konzept | Grund für Verzicht |
|-----------------------------|--------------------|
| Teilearten (Schrauben, Muttern usw.) | Nicht gefordert. |
| Teil löschen | Nicht gefordert. |
| "Bauteil bearbeiten" allgemein | Gefordert ist nur die Bestandsänderung. Die Teilenummer bleibt fest. |
| Sortierung nach verschiedenen Kriterien | Gefordert ist nur nach Teilenummer. |
| `qsort` / eigene Sortierfunktion | Entfällt, weil das Array durch sortiertes Einfügen immer sortiert ist. |
| Dynamisches Array (`realloc`) | 100 Plätze reichen für das Mockup. Möglicher späterer Ausbau. |
| Suche nach Bezeichnung | Nicht gefordert. |
| Dauerhafte Speicherung | Kunde hat explizit darauf verzichtet. |
| Farbige CLI | Kür, erst wenn alles andere läuft. |

Extras nur umsetzen, wenn Zeit bleibt, und in der Reflexion bewusst benennen.

---

## 7. Offene Fragen

1. **"Info" im Struct:** Ist damit die Bezeichnung gemeint? Dann heißt das Feld `name`. Falls mehr gemeint ist (z. B. Beschreibung, Lagerort), ist das nicht gefordert.
2. **Führende Nullen:** Sind "0123" und "123" dasselbe Teil? Falls nicht, muss die Teilenummer ein String sein und Vergleich/Sortierung ändern sich (`strcmp` statt `<`).
3. **Gültiger Bereich der Teilenummer:** Nur positiv? Obergrenze? "Meist vierstellig" lässt auch andere Längen zu.
4. **"Verwaltung von Teilenummern"** in den Gruppennotizen ist unvollständig. Falls das die nachträgliche Anforderungsänderung ist, Wortlaut festhalten und Auswirkungen auf die Module prüfen.
5. **Bestand beim Anlegen:** Darf ein Teil mit Bestand 0 eingetragen werden? (Vermutlich ja.)
6. **Verhalten bei vollem Lager:** Reicht eine Fehlermeldung, oder ist das ein Grund für `realloc`?

---

## 8. KI-Notizen für die Reflexion

Stichworte laufend während des Tages ergänzen. Am Ende daraus 2 bis 3 Statements für `reflexion-vorlage.md` ableiten.

Worauf achten:
- Schlägt die KI Binärsuche vor, ohne auf die Sortier-Voraussetzung hinzuweisen?
- Verwendet generierter Code `scanf("%s")` ohne Längenbegrenzung oder prüft den Rückgabewert von `scanf` nicht?
- Fehlt `const` bei lesenden Pointer-Parametern?
- Mischt die KI Ein-/Ausgabe in die Lagerlogik?
- Baut die KI ungefragt Extras ein (Löschen, Datei-Speicherung, Hash-Tabelle)?
- Off-by-one-Fehler beim Verschieben im Array?

| Zeit | Situation | Hilfreich / Verworfen | Warum |
|------|-----------|------------------------|-------|
| | | | |
| | | | |
| | | | |

Leitfragen für die Statements:
- Wo hat die KI am meisten geholfen?
- Wo musste ein Vorschlag korrigiert oder verworfen werden, und warum?
- Was würden wir beim nächsten Mal anders an die KI herantragen?
