# Exoplanet Habitability Ranker

**Team Parallax (solo project)** | Author: Egamov Muxammadali
Computer Programming (4-CPR-10-386), Central Asian University, Fall 2026-2027

A console program written in C++ that compares exoplanets with Earth. You enter a planet's size and temperature, and the program gives it an **Earth-likeness score from 0 to 100**, a **tier**, and a **habitable verdict (YES / MAYBE / NO)**. All planets are ranked from most to least Earth-like.

> Earth is the benchmark: radius = 1 Earth radius, temperature = 15 C.

## Features

1. **Add a planet** (name, radius, temperature) with full input validation
2. **Show ranking** as a table with score bars, tiers and habitable verdicts
3. **Search** by name (case-insensitive, partial names work)
4. **Delete** a planet
5. **Save** planets to `planets.txt` (they are loaded again at start-up)
6. **Export an HTML report** (optional extra, `report.html`)
7. **Exit** (asks to save if there are unsaved changes)

## How the score works

- **Radius closeness** = 100 minus the % difference from Earth's radius (never below 0)
- **Temperature closeness** = 100 minus 1 point per degree Celsius away from 15 C (never below 0)
- **Score** = (radius closeness + temperature closeness) / 2, rounded to 1 decimal
- **Tier:** 80 or more = MAIN CHARACTER, 50 or more = SIDE QUEST, below 50 = NPC

## How the habitable verdict works

The verdict is separate from the score. The score says how *similar to Earth* a planet is. The verdict says whether life is *possible*.

| Verdict | Rule |
|---|---|
| YES | Rocky size (0.5 to 1.75 Earth radii) and temperature from 0 to 100 C (water can be liquid) |
| MAYBE | Rocky size and temperature from -50 to 0 C (cold, but an atmosphere could warm it) |
| NO | Too big (probably a gas planet), too small (no atmosphere), too hot or too cold |

This is a **simplified educational model**, not a real measurement. Real habitability depends on much more (atmosphere, water, the star).

## Project structure

| File | Purpose |
|---|---|
| `main.cpp` | Menu loop and program flow |
| `planets.h` | `struct Planet`, constants and function declarations |
| `planets.cpp` | Scoring, habitability, sorting, search, add/delete, input checks, files, HTML report |
| `planets.txt` | Saved data, one planet per line: `name|radius|temperatureC` |

C++ concepts used: structures, arrays, functions and a header file, loops and `switch`, strings and `getline`, file handling (`ifstream` / `ofstream`), references, and input validation with `cin`.

## How to compile and run

You need a C++ compiler such as **g++** (C++17). The only libraries used are from the standard library.

```
g++ -std=c++17 main.cpp planets.cpp -o ranker
```

Run it **from the folder that contains `planets.txt`**:

- Windows (PowerShell): `.\ranker`
- Mac / Linux: `./ranker`

If your terminal shows strange symbols instead of colors, set `USE_COLOR = false;` in `planets.h` and compile again.

## Sample session

Option 2 (Show ranking) with the included `planets.txt`:

```
   #  PLANET                    EARTH-LIKENESS          SCORE  TIER            HABITABLE
 ---------------------------------------------------------------------------------------
   1  TRAPPIST-1 d              [##################..]  88.50  MAIN CHARACTER  YES
   2  TOI-700 d                 [#################...]  82.90  MAIN CHARACTER  MAYBE
   3  TRAPPIST-1 e              [###############.....]  74.90  SIDE QUEST      MAYBE
   4  Kepler-452 b              [###########.........]  56.90  SIDE QUEST      MAYBE
   5  Venus                     [##########..........]  47.50  NPC             NO
   6  Kepler-186 f              [########............]  41.50  NPC             NO
   7  Mars                      [########............]  37.50  NPC             NO
   8  LHS 1140 b                [######..............]  32.40  NPC             MAYBE

Best candidate: TRAPPIST-1 d (score 88.50)
Habitable: 1 YES, 4 MAYBE, 3 NO
```

Option 3 (Search) with a name that does not exist:

```
ERROR 404: habitable planet not found
Maybe it is in another galaxy.
```

Option 1 (Add a planet) with name `Earth Twin`, radius `1`, temperature `15`:

```
Added Earth Twin: score 100.00 (MAIN CHARACTER).
Habitable? YES - rocky size and a liquid-water temperature.
A perfect Earth twin?! Pack your bags, we are moving!
```

Invalid input is rejected and asked again (letters and numbers out of range):

```
Your move (1-7): abc
Houston, we have a typo. Enter a whole number from 1 to 7.
```

## Screenshots

All screenshots are in the `screenshots/` folder:

- `screenshots/menu.png` - main menu
- `screenshots/ranking.png` - ranking table
- `screenshots/add-planet.png` - adding a planet that matches Earth
- `screenshots/gas-giant.png` - a high score that is still not habitable
- `screenshots/search.png` - search by name and the 404 message
- `screenshots/invalid-input.png` - invalid input is rejected
- `screenshots/flowchart.png` - main program flow

![Ranking](screenshots/ranking.png)
![Flowchart](screenshots/flowchart.png)

## Notes about the data

The sample planets in `planets.txt` use **approximate public values**. The exoplanet temperatures are estimated equilibrium temperatures converted from kelvin to Celsius, and Mars and Venus use average surface temperatures. They are for demonstration only.

## AI acknowledgment

Parts of this code were drafted with Claude (Anthropic), then reviewed, compiled and tested by the author. This is also stated in the comments at the top of each source file and in the project report.

## Possible future improvements

- Add star energy and planet mass to the score
- Use classes and `vector` instead of a fixed array
- Import real data from the NASA Exoplanet Archive
