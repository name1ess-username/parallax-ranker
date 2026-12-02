// planets.cpp - all the logic of the Exoplanet Habitability Ranker
// Exoplanet Habitability Ranker | Team Parallax | Computer Programming (4-CPR-10-386)
//
// AI assistance: this file was drafted with Claude (Anthropic) and then
// reviewed, compiled and tested by the author. (Also acknowledged in the report.)

#include "planets.h"

#include <cmath>       // fabs, floor
#include <cstdlib>     // exit, atof
#include <fstream>     // ifstream, ofstream (files)
#include <iomanip>     // setw, setprecision
#include <iostream>
#include <sstream>     // only used by the HTML report

using namespace std;

const int TIER_WIDTH = 14;   // length of "MAIN CHARACTER", used to line up the table

// =====================================================================
// Small helpers
// =====================================================================

// Returns a copy of s in lower case (so "Mars" and "mars" are the same).
string toLower(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    }
    return s;
}

// Finds a planet by exact name (ignoring upper/lower case). Returns its position, or -1.
int findExact(const Planet planets[], int count, const string& name) {
    for (int i = 0; i < count; i++) {
        if (toLower(planets[i].name) == toLower(name)) return i;
    }
    return -1;
}

// Numbers as text, used by the HTML report: one decimal (82.9) or as short as possible (1.14).
string oneDecimal(double value) {
    ostringstream oss;
    oss << fixed << setprecision(1) << value;
    return oss.str();
}

string plainNumber(double value) {
    ostringstream oss;
    oss << setprecision(6) << value;
    return oss.str();
}

// Terminal colour codes (just copy-paste values). Set USE_COLOR to false in planets.h to turn colours off.
const string RESET  = "\033[0m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN   = "\033[36m";
const string GRAY   = "\033[90m";

// Gives a tier or verdict word its colour.
string colored(const string& word) {
    if (!USE_COLOR) return word;
    if (word == "MAIN CHARACTER" || word == "MAYBE") return YELLOW + word + RESET;
    if (word == "SIDE QUEST") return CYAN + word + RESET;
    if (word == "NPC") return GRAY + word + RESET;
    if (word == "YES") return GREEN + word + RESET;
    return RED + word + RESET;           // "NO"
}

// =====================================================================
// Input: each function asks again until the user types something valid
// =====================================================================

// Reads a whole number from minValue to maxValue.
int readInt(const string& prompt, int minValue, int maxValue) {
    int value = 0;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= minValue && value <= maxValue) {
            cin.ignore(1000, '\n');          // throw away the rest of the line
            return value;
        }
        if (cin.eof()) exit(0);              // input was closed (Ctrl+D): stop instead of looping forever
        cout << "Houston, we have a typo. Enter a whole number from " << minValue << " to " << maxValue << ".\n";
        cin.clear();                         // forget the error
        cin.ignore(1000, '\n');              // throw away the bad line
    }
}

// Reads a decimal number from minValue to maxValue (same idea as readInt).
double readDouble(const string& prompt, double minValue, double maxValue) {
    double value = 0.0;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= minValue && value <= maxValue) {
            cin.ignore(1000, '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cout << "Houston, we have a typo. Enter a number from " << minValue << " to " << maxValue << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Reads a name. getline is used because names contain spaces (like "TOI-700 d").
// The '|' character is not allowed because it separates the fields in planets.txt.
string readName(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        if (!getline(cin, name)) exit(0);    // input was closed
        if (name.empty() || (int)name.size() > MAX_NAME_LEN || name.find('|') != string::npos) {
            cout << "A name must be 1 to " << MAX_NAME_LEN << " characters and cannot contain '|'.\n";
        } else {
            return name;
        }
    }
}

// Anything that does not start with y counts as "no" (the safe choice).
bool readYesNo(const string& prompt) {
    string answer;
    cout << prompt;
    getline(cin, answer);
    return !answer.empty() && (answer[0] == 'y' || answer[0] == 'Y');
}

// =====================================================================
// Scoring: 50% radius + 50% temperature, both compared with Earth
// =====================================================================

// Radius: 100 minus the % difference from Earth's radius, never below 0.
double radiusCloseness(double radius) {
    double score = 100.0 - fabs(radius - EARTH_RADIUS) / EARTH_RADIUS * 100.0;
    if (score < 0.0) score = 0.0;
    return score;
}

// Temperature: lose 1 point per degree Celsius away from Earth's 15 C, never below 0.
// (A % difference does not work in Celsius, because 0 C is not a "real" zero.)
double tempCloseness(double tempC) {
    double score = 100.0 - fabs(tempC - EARTH_TEMP_C);
    if (score < 0.0) score = 0.0;
    return score;
}

// Score 0-100, rounded to 1 decimal.
double calcScore(const Planet& p) {
    double raw = (radiusCloseness(p.radius) + tempCloseness(p.tempC)) / 2.0;
    return floor(raw * 10.0 + 0.5) / 10.0;
}

string tierOf(double score) {
    if (score >= MAIN_CHARACTER_MIN) return "MAIN CHARACTER";
    if (score >= SIDE_QUEST_MIN)     return "SIDE QUEST";
    return "NPC";
}

// Is the planet habitable? Two questions: is it ROCKY, and is it the right TEMPERATURE?
// Returns "YES", "MAYBE" or "NO" and puts the reason into 'reason'.
// (The score says how SIMILAR to Earth a planet is; this says if life is POSSIBLE.)
string habitability(const Planet& p, string& reason) {
    string verdict = "NO";
    if (p.radius > ROCKY_MAX_RADIUS)      reason = "too big, probably a gas planet with no solid ground";
    else if (p.radius < ROCKY_MIN_RADIUS) reason = "too small to hold on to an atmosphere";
    else if (p.tempC > LIQUID_MAX_TEMP)   reason = "too hot, water would boil away";
    else if (p.tempC < WARMABLE_MIN_TEMP) reason = "too cold, everything would be frozen";
    else if (p.tempC < LIQUID_MIN_TEMP) {
        reason = "rocky but cold, an atmosphere could warm it up";
        verdict = "MAYBE";
    } else {
        reason = "rocky size and a liquid-water temperature";
        verdict = "YES";
    }
    return verdict;
}

void updateScores(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        planets[i].score = calcScore(planets[i]);
        planets[i].tier = tierOf(planets[i].score);
    }
}

// The program reacts to a planet. Extreme planets get a special reaction first.
string reactionFor(const Planet& p) {
    if (p.score >= 99.5)  return "A perfect Earth twin?! Pack your bags, we are moving!";
    if (p.radius > 4.0)   return "A giant! You would have nowhere to stand.";
    if (p.tempC > 120.0)  return "Yikes, it is hot enough to melt your sneakers.";
    if (p.tempC < -120.0) return "Brrr, a frozen wasteland. Bring a very big coat.";
    if (p.tier == "MAIN CHARACTER") return "Main character energy! This world could really be home.";
    if (p.tier == "SIDE QUEST")     return "Interesting... not Earth, but worth a mission.";
    return "Not a great neighbourhood. Nobody is moving here.";
}

// =====================================================================
// Ranking, table and search
// =====================================================================

// Bubble sort, best score first. It swaps only when the left score is STRICTLY smaller,
// so planets with equal scores keep their order (this is called a stable sort).
void sortByScore(Planet planets[], int count) {
    for (int pass = 0; pass < count - 1; pass++) {
        for (int i = 0; i < count - 1 - pass; i++) {
            if (planets[i].score < planets[i + 1].score) {
                Planet temp = planets[i];
                planets[i] = planets[i + 1];
                planets[i + 1] = temp;
            }
        }
    }
}

// The title line of the table.
void printHeader() {
    cout << "\n " << right << setw(3) << "#" << "  " << left << setw(MAX_NAME_LEN) << "PLANET" << "  "
         << setw(23) << "EARTH-LIKENESS" << right << setw(6) << "SCORE" << "  "
         << left << setw(TIER_WIDTH) << "TIER" << "  HABITABLE\n"
         << " " << string(87, '-') << "\n";
}

// One planet = one row of the table.
void printRow(int rank, const Planet& p) {
    string reason;
    string verdict = habitability(p, reason);
    int filled = (int)(p.score / 5 + 0.5);               // score bar: 20 characters, '#' = filled
    cout << " " << right << setw(3) << rank << "  " << left << setw(MAX_NAME_LEN) << p.name
         << "  [" << string(filled, '#') << string(20 - filled, '.') << "] "
         << right << setw(6) << p.score << "  "
         << colored(p.tier) << string(TIER_WIDTH - p.tier.size(), ' ')   // colour codes count as characters, so we pad by hand
         << "  " << colored(verdict) << "\n";
}

void printRanking(const Planet planets[], int count) {
    if (count == 0) {
        cout << "\nNo planets yet. Add one (option 1) or create planets.txt.\n";
        return;
    }
    printHeader();
    int yes = 0, maybe = 0, best = -1;     // best = first planet that is not "NO" (the list is best-first)
    for (int i = 0; i < count; i++) {
        string reason;
        string verdict = habitability(planets[i], reason);
        if (verdict == "YES") yes++;
        if (verdict == "MAYBE") maybe++;
        if (best < 0 && verdict != "NO") best = i;
        printRow(i + 1, planets[i]);
    }
    if (best >= 0) cout << "\nBest candidate: " << planets[best].name << " (score " << planets[best].score << ")\n";
    else cout << "\nNo habitable candidates in this list.\n";
    cout << "Habitable: " << yes << " YES, " << maybe << " MAYBE, " << count - yes - maybe << " NO\n";
}

// Case-insensitive search: "kepler" finds every planet with "kepler" in its name.
int searchByName(const Planet planets[], int count, const string& query) {
    string q = toLower(query);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (toLower(planets[i].name).find(q) != string::npos) {
            if (found == 0) printHeader();
            printRow(i + 1, planets[i]);     // i + 1 = rank, because the array is sorted
            found++;
        }
    }
    if (found == 0) cout << "\nERROR 404: habitable planet not found\nMaybe it is in another galaxy.\n";
    return found;
}

// =====================================================================
// Add and delete
// =====================================================================

// Asks for a new planet and adds it to the array. Returns true if a planet was added.
bool addPlanet(Planet planets[], int& count) {
    if (count >= MAX_PLANETS) {
        cout << "The list is full (" << MAX_PLANETS << " planets maximum).\n";
        return false;
    }
    Planet p;
    p.name = readName("Planet name: ");
    if (findExact(planets, count, p.name) >= 0) {
        cout << "A planet with that name already exists.\n";
        return false;
    }
    p.radius = readDouble("Radius in Earth radii (Earth = 1): ", MIN_RADIUS, MAX_RADIUS);
    p.tempC  = readDouble("Temperature in Celsius (Earth is about 15): ", MIN_TEMP, MAX_TEMP);
    p.score  = calcScore(p);
    p.tier   = tierOf(p.score);
    planets[count] = p;
    count++;

    string reason;
    string verdict = habitability(p, reason);
    cout << "\nAdded " << p.name << ": score " << p.score << " (" << colored(p.tier) << ").\n"
         << "Habitable? " << colored(verdict) << " - " << reason << ".\n" << reactionFor(p) << "\n";
    return true;
}

// Deletes a planet by name: every planet after it moves one place to the left.
bool deletePlanet(Planet planets[], int& count) {
    int index = findExact(planets, count, readName("Name of the planet to delete: "));
    if (index < 0) {
        cout << "No planet with that name.\n";
        return false;
    }
    if (!readYesNo("Delete " + planets[index].name + "? (y/n): ")) {
        cout << "Okay, nothing was deleted.\n";
        return false;
    }
    for (int i = index; i < count - 1; i++) {
        planets[i] = planets[i + 1];         // shift left
    }
    count--;
    cout << "Deleted. It was swallowed by a black hole.\n";
    return true;
}

// =====================================================================
// HTML report
// The C++ program only writes a TEXT file full of HTML tags (like <h1> and <td>).
// The browser turns that text into a nice page. The look comes from the CSS
// part inside <style> ... </style>.
// =====================================================================

// Planet names come from the user, so we turn < > & into safe HTML text.
string htmlEscape(const string& text) {
    string result;
    for (size_t i = 0; i < text.size(); i++) {
        char c = text[i];
        if (c == '&')      result += "&amp;";
        else if (c == '<') result += "&lt;";
        else if (c == '>') result += "&gt;";
        else               result += c;
    }
    return result;
}

// The CSS class of a tier decides its colour on the page.
string tierClass(const string& tier) {
    if (tier == "MAIN CHARACTER") return "main";
    if (tier == "SIDE QUEST") return "side";
    return "npc";
}

bool exportHtml(const string& filename, const Planet planets[], int count) {
    ofstream out(filename.c_str());
    if (!out) return false;

    // ---- Part 1: fixed top of the page (the CSS style = the looks) ----
    out << R"(<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Parallax Exoplanet Ranker</title>
<style>
  /* page background: dark space gradient */
  body { margin: 0; padding: 40px 16px; font-family: Arial, sans-serif; color: #e8ecff;
         background: linear-gradient(160deg, #050816, #0b1b4a); min-height: 100vh; }

  /* tiny stars: little white dots repeated over the whole page */
  body::before { content: ''; position: fixed; top: 0; left: 0; right: 0; bottom: 0; z-index: -1;
                 opacity: 0.7; background-size: 220px 180px;
                 background-image: radial-gradient(2px 2px at 20px 30px, white, transparent),
                                   radial-gradient(1px 1px at 90px 70px, white, transparent),
                                   radial-gradient(2px 2px at 160px 120px, #9ad6ff, transparent),
                                   radial-gradient(1px 1px at 40px 150px, white, transparent); }

  .wrap  { max-width: 950px; margin: 0 auto; }
  h1     { margin: 0; font-size: 2.4em; color: white; text-shadow: 0 0 18px #4ecdc4; }
  .sub   { color: #9aa7d8; margin: 8px 0 22px 0; }

  /* the "top pick" box */
  .pick  { background: rgba(255, 255, 255, 0.07); border: 1px solid #c9a227;
           border-radius: 14px; padding: 16px 20px; margin-bottom: 24px; font-size: 1.15em; }

  /* the table */
  .scroll { overflow-x: auto; }
  table  { width: 100%; border-collapse: collapse; background: rgba(255, 255, 255, 0.05);
           border-radius: 14px; overflow: hidden; }
  th     { text-align: left; padding: 12px; background: rgba(255, 255, 255, 0.1); color: #c9a227; }
  td     { padding: 12px; border-top: 1px solid rgba(255, 255, 255, 0.08); }
  tr:hover td { background: rgba(255, 255, 255, 0.06); }

  /* the score bar */
  .bar   { background: #1a2552; border-radius: 8px; height: 12px; min-width: 140px; }
  .fill  { height: 12px; border-radius: 8px; }

  /* the tier badge */
  .badge { padding: 3px 10px; border-radius: 20px; font-size: 0.8em; font-weight: bold; white-space: nowrap; }

  /* one colour per tier (the row gets the class main / side / npc) */
  .main .fill { background: #c9a227; }   .main .badge { background: #c9a227; color: #111111; }
  .side .fill { background: #4ecdc4; }   .side .badge { background: #4ecdc4; color: #06221f; }
  .npc  .fill { background: #5a6aa0; }   .npc  .badge { background: #3a4670; color: #cdd6ff; }

  /* habitable verdict colours */
  .hab    { font-weight: bold; font-size: 0.85em; }
  .yes    { color: #6be585; }
  .maybe  { color: #ffd166; }
  .no     { color: #ff8a8a; }
  .why    { color: #8d99c9; font-size: 0.78em; margin-top: 3px; }

  .foot  { color: #7c88b8; font-size: 0.85em; margin-top: 24px; }
</style>
</head>
<body>
<div class='wrap'>
<h1>&#127757; Parallax Exoplanet Ranker</h1>
<p class='sub'>Earth is the benchmark. Who is the best new home?<br>
Score = 50% radius + 50% temperature, both compared with Earth.<br>
)";
    out << "Habitable? YES = rocky size (" << plainNumber(ROCKY_MIN_RADIUS) << " to "
        << plainNumber(ROCKY_MAX_RADIUS) << " Earth radii) + liquid-water temperature ("
        << plainNumber(LIQUID_MIN_TEMP) << " to " << plainNumber(LIQUID_MAX_TEMP) << "&deg;C).<br>\n"
        << "MAYBE = rocky but cold (down to " << plainNumber(WARMABLE_MIN_TEMP)
        << "&deg;C): an atmosphere could warm it. Anything else = NO.</p>\n";

    // ---- Part 2: the parts that depend on your data ----
    if (count == 0) {
        out << "<div class='pick'>No planets yet. Add some in the program!</div>\n";
    } else {
        int best = -1;                       // first planet that is not "NO"
        for (int i = 0; i < count && best < 0; i++) {
            string reason;
            if (habitability(planets[i], reason) != "NO") best = i;
        }
        if (best >= 0) {
            string reason;
            out << "<div class='pick'>&#11088; Best candidate: <b>" << htmlEscape(planets[best].name)
                << "</b> (score " << oneDecimal(planets[best].score) << ", habitable: "
                << habitability(planets[best], reason) << ")</div>\n";
        } else {
            out << "<div class='pick'>No habitable candidates in this list. Slim pickings out there.</div>\n";
        }

        out << "<div class='scroll'>\n<table>\n"
            << "<tr><th>#</th><th>Planet</th><th>Earth-likeness</th><th>Score</th>"
            << "<th>Tier</th><th>Habitable?</th><th>Radius</th><th>Temp (&deg;C)</th></tr>\n";

        for (int i = 0; i < count; i++) {
            string reason;
            string verdict = habitability(planets[i], reason);
            out << "<tr class='" << tierClass(planets[i].tier) << "'>"
                << "<td>" << i + 1 << "</td>"
                << "<td><b>" << htmlEscape(planets[i].name) << "</b></td>"
                << "<td><div class='bar'><div class='fill' style='width:"
                << oneDecimal(planets[i].score) << "%'></div></div></td>"
                << "<td>" << oneDecimal(planets[i].score) << "</td>"
                << "<td><span class='badge'>" << planets[i].tier << "</span></td>"
                << "<td><span class='hab " << toLower(verdict) << "'>" << verdict << "</span>"
                << "<div class='why'>" << reason << "</div></td>"
                << "<td>" << plainNumber(planets[i].radius) << "</td>"
                << "<td>" << plainNumber(planets[i].tempC) << "</td>"
                << "</tr>\n";
        }
        out << "</table>\n</div>\n";
    }

    // ---- Part 3: fixed bottom of the page ----
    out << R"(<p class='foot'>Made by Team Parallax with C++. Scores come from a simplified educational model:
radius and temperature compared with Earth (15&deg;C). The habitable verdict uses simple rules,
not real measurements. Real habitability needs much more.</p>
</div>
</body>
</html>
)";

    return out.good();
}

// =====================================================================
// Files: one planet per line  ->  name|radius|temperature in Celsius
// (names contain spaces, so we use '|' to separate the fields)
// =====================================================================

bool savePlanets(const string& filename, const Planet planets[], int count) {
    ofstream out(filename.c_str());
    if (!out) return false;
    out << setprecision(10);
    for (int i = 0; i < count; i++) {
        out << planets[i].name << '|' << planets[i].radius << '|' << planets[i].tempC << '\n';
    }
    return out.good();
}

// Returns how many planets were loaded, or -1 if the file does not exist.
int loadPlanets(const string& filename, Planet planets[]) {
    ifstream in(filename.c_str());
    if (!in) return -1;

    int count = 0;
    string line;
    while (count < MAX_PLANETS && getline(in, line)) {
        int first = line.find('|');                  // position of the first '|'
        int second = line.find('|', first + 1);      // position of the second '|'
        if (first < 0 || second < 0) continue;       // blank or broken line: skip it

        double radius = atof(line.substr(first + 1, second - first - 1).c_str());   // text between the two '|'
        double tempC = atof(line.substr(second + 1).c_str());                       // text after the second '|'
        if (radius < MIN_RADIUS || radius > MAX_RADIUS) continue;                   // nonsense value: skip it

        planets[count].name = line.substr(0, first);                                // text before the first '|'
        planets[count].radius = radius;
        planets[count].tempC = tempC;
        count++;
    }
    return count;
}
