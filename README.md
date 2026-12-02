# Lagerverwaltung – GdI-Zwischenprojekt

Ein einfaches Programm zur Verwaltung von Ersatzteilen, geschrieben in C.

> **Hinweis:** Dies ist ein **Studienprojekt** (Zwischenprojekt im Modul *Grundlagen der Informatik*) und kein Produkt für den echten Einsatz. Die „MechaTech GmbH“ ist ein fiktiver Kunde aus der Aufgabenstellung. Ziel des Projekts ist das Üben von Teamarbeit mit Git, sauberem Programmieren in C und dem kritischen Umgang mit KI-Werkzeugen.

---

## Inhalt

1. [Aufgabe](#aufgabe)
2. [Funktionsumfang](#funktionsumfang)
3. [Bauen und Starten](#bauen-und-starten)
4. [Aufbau des Codes](#aufbau-des-codes)
5. [Wichtige Designentscheidungen](#wichtige-designentscheidungen)
6. [Vorgehen](#vorgehen)
7. [Bewusst weggelassen](#bewusst-weggelassen)

---

## Aufgabe

Der (fiktive) Kunde wünscht sich ein **Mockup**, mit dem er die Bedienung einer Ersatzteilverwaltung ausprobieren kann:

- neue Ersatzteile mit Teilenummer, Bezeichnung und Lagerbestand eintragen
- Teilenummern sind eindeutig, meist vierstellig und werden nicht in aufsteigender Reihenfolge eingegeben
- eine nach Teilenummer sortierte Liste aller Teile anzeigen
- ein Teil über seine Teilenummer suchen
- den Lagerbestand bei Lieferung und Entnahme ändern
- keine dauerhafte Speicherung: Beim Beenden sind alle Daten weg

Die vollständigen Anforderungen und der Umsetzungsplan stehen in [anforderungen-und-plan.md](anforderungen-und-plan.md).

## Funktionsumfang

Das Programm läuft in der Konsole und bietet ein Menü mit:

| Menüpunkt | Funktion |
|---|---|
| `[1]` Teil hinzufügen | Teilenummer, Bezeichnung und Bestand eingeben. Doppelte Nummern werden abgelehnt. |
| `[2]` Alle Teile anzeigen | Liste aller Teile, automatisch nach Teilenummer sortiert |
| `[3]` Teil suchen | Teil über die Teilenummer finden |
| `[4]` Bestand ändern | Zugang (z. B. `10`) oder Abgang (z. B. `-3`). Ein negativer Bestand wird abgelehnt. |
| `[0]` Beenden | Programm verlassen, alle Daten werden verworfen |

Fehleingaben wie Buchstaben statt Zahlen, leere Eingaben oder zu lange Bezeichnungen bringen das Programm nicht durcheinander. Es fragt einfach erneut nach.

## Bauen und Starten

Das Projekt besteht aus mehreren `.c`-Dateien, die **zusammen** kompiliert werden müssen.

**Terminal (macOS / Linux):**

```bash
clang -Wall -Wextra Code/*.c -o Code/main     # oder gcc statt clang
./Code/main                                   # startet mit leerem Lager
./Code/main --testdata                        # startet mit Beispielteilen
```

**Visual Studio (Windows):** Alle `.c`- und `.h`-Dateien aus `Code/` zum Projekt hinzufügen. Den Parameter `--testdata` unter *Projekteigenschaften → Debugging → Befehlsargumente* eintragen.

Die farbige Ausgabe wurde unter macOS getestet. Unter Windows schaltet das Programm die Farben beim Start selbst frei (ab Windows 10).

## Aufbau des Codes

```
Code/
├── sparePart.h / sparePart.c   Datenstrukturen und Lagerlogik
├── cli.h / cli.c               Benutzeroberfläche (Menü, Eingaben, Meldungen)
└── main.c                      Programmstart: Parameter auswerten, Menü starten
```

| Modul | Aufgabe |
|---|---|
| **`sparePart`** | Typen `SparePart` (ein Teil) und `Warehouse` (das Lager) sowie die Funktionen `initWarehouse`, `addPart`, `findPart`, `changeStock`, `printPart`, `printWarehouse` und `loadTestData` |
| **`cli`** | Alles, was der Nutzer sieht und eingibt. Nach außen gibt es nur `runCli()`. Das Modul nutzt ausschließlich die Funktionen aus `sparePart.h`. |
| **`main`** | Wertet den Parameter `--testdata` aus (`argc`/`argv`) und startet die Oberfläche |

## Wichtige Designentscheidungen

- **Das Lager ist immer sortiert.** `addPart` fügt jedes Teil direkt an der richtigen Stelle ein. Deshalb braucht die Liste keine eigene Sortierfunktion, und die Suche kann eine schnelle **Binärsuche** verwenden.
- **Eindeutige Teilenummern** prüft `addPart` beim Einfügen. Ein Duplikat wird abgelehnt.
- **Logik und Oberfläche sind getrennt.** Die Lagerfunktionen melden Fehler nur über Rückgabewerte (`RESULT_OK`, `ERROR_DUPLICATE`, …). Welche Meldung der Nutzer sieht, entscheidet die Oberfläche. So betrifft eine spätere Änderung, etwa eine andere Oberfläche oder das Speichern in einer Datei, nur ein Modul.
- **Festes Array mit 100 Plätzen.** Für die erwarteten 30–40 Teile reicht das.
- **Robuste Eingabe.** Eingaben werden zeilenweise mit `fgets` gelesen und geprüft, nicht mit `scanf("%s")` ohne Längenbegrenzung.
- **Konventionen:** Bezeichner auf Englisch in camelCase, Typen in PascalCase, Konstanten in GROSSBUCHSTABEN, Kommentare auf Deutsch.

## Vorgehen

1. **Planung:** Anforderungen aus der Kundenmail herausgearbeitet, Designentscheidungen und offene Fragen festgehalten ([anforderungen-und-plan.md](anforderungen-und-plan.md)).
2. **Schrittweise Umsetzung:** zuerst der Header mit allen Deklarationen, dann eine Funktion nach der anderen. Nach jedem Schritt sollte das Programm kompilieren und getestet sein.
3. **Testen:** Jede Funktion wurde mit eigenen Testfällen geprüft, auch mit Randfällen wie leerem Lager, vollem Lager, Duplikaten und Fehleingaben. Die ausführliche Testversion von `main.c` ist in der Git-Historie erhalten (Commit `cbd0a4d`).
4. **Oberfläche:** Die Konsolenoberfläche entstand zuletzt als eigenes Modul auf einem eigenen Branch, damit sie unabhängig von der Logik bleibt und sich leicht rückgängig machen lässt.
5. **Teamarbeit mit Git:** Arbeit auf Feature-Branches, Zusammenführung über Pull Requests bzw. Merges in `main`.
6. **KI-Einsatz:** Beim Programmieren wurde ein KI-Assistent genutzt. Vorgeschlagener Code wurde getestet und kritisch geprüft. Dabei sind auch Fehler im KI-Code aufgefallen und korrigiert worden. Die Erfahrungen fließen in die Reflexion ein, die Teil der Abgabe ist.

## Bewusst weggelassen

Folgendes ist **nicht** gefordert und wurde deshalb nicht umgesetzt (YAGNI):

- Teile löschen oder Teilenummern ändern
- Suche nach Bezeichnung oder Sortierung nach anderen Kriterien
- dauerhafte Speicherung in Datei oder Datenbank
- dynamisch wachsendes Lager

## Lizenz

[MIT](LICENSE)
