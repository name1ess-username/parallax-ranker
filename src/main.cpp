// main.cpp - menu and program flow
// Exoplanet Habitability Ranker | Team Parallax | Computer Programming (4-CPR-10-386)
//
// AI assistance: this file was drafted with Claude (Anthropic) and then
// reviewed, compiled and tested by the author. (Also acknowledged in the report.)

#include <iomanip>     // setprecision
#include <iostream>
#include <string>

#include "planets.h"

using namespace std;

const string DATA_FILE = "planets.txt";
const string HTML_FILE = "report.html";

void printMenu() {
    cout << "\n========== PARALLAX EXOPLANET RANKER ==========\n"
         << " 1. Add a planet\n"
         << " 2. Show ranking\n"
         << " 3. Search a planet by name\n"
         << " 4. Delete a planet\n"
         << " 5. Save planets to file\n"
         << " 6. Export HTML report\n"
         << " 7. Exit\n"
         << "===============================================\n";
}

int main() {
    Planet planets[MAX_PLANETS];
    int count = 0;
    bool unsaved = false;      // true when there are changes not yet saved to the file

    cout << fixed << setprecision(2);   // print decimal numbers like 88.50 everywhere

    cout << R"(
   *    .        *       .      *    .
        _____            .
     .-'     '-.   *         PARALLAX
    /  o     o  \       EXOPLANET RANKER
   |      ^      |   Earth is the benchmark
    \   '---'   /     .
     '-._____.-'   *       .
)";

    // Load saved planets at start-up
    int loaded = loadPlanets(DATA_FILE, planets);
    if (loaded < 0) {
        cout << "No " << DATA_FILE << " found yet. Starting with an empty list.\n";
    } else {
        count = loaded;
        updateScores(planets, count);
        sortByScore(planets, count);
        cout << "Telescope online! Loaded " << count << " planets from " << DATA_FILE << ".\n";
    }

    bool running = true;
    while (running) {
        printMenu();
        switch (readInt("Your move (1-7): ", 1, 7)) {
            case 1:
                if (addPlanet(planets, count)) {
                    sortByScore(planets, count);
                    unsaved = true;
                }
                break;
            case 2:
                printRanking(planets, count);
                break;
            case 3:
                searchByName(planets, count, readName("Search for: "));
                break;
            case 4:
                if (deletePlanet(planets, count)) unsaved = true;
                break;
            case 5:
                if (savePlanets(DATA_FILE, planets, count)) {
                    cout << "Saved " << count << " planets to " << DATA_FILE << ". Safe from the void!\n";
                    unsaved = false;
                } else cout << "ERROR: could not write " << DATA_FILE << ".\n";
                break;
            case 6:
                if (exportHtml(HTML_FILE, planets, count)) cout << "Report created: " << HTML_FILE << ". Open it in your browser!\n";
                else cout << "ERROR: could not write " << HTML_FILE << ".\n";
                break;
            case 7:
                if (unsaved && readYesNo("You have unsaved changes. Save before exiting? (y/n): ")) {
                    savePlanets(DATA_FILE, planets, count);
                }
                running = false;
                break;
        }
    }

    cout << "\nWhere is everybody? We ranked the real estate. Bye!\n";
    return 0;
}
