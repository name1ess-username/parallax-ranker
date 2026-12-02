// planets.h - data type, constants and function declarations
// Exoplanet Habitability Ranker | Team Parallax | Computer Programming (4-CPR-10-386)
//
// AI assistance: this file was drafted with Claude (Anthropic) and then
// reviewed, compiled and tested by the author. (Also acknowledged in the report.)

#ifndef PLANETS_H
#define PLANETS_H

#include <string>

// ---------- constants ----------
const int MAX_PLANETS = 100;
const int MAX_NAME_LEN = 24;
const bool USE_COLOR = true;            // set to false if your terminal shows strange symbols

const double EARTH_RADIUS = 1.0;        // Earth radii
const double EARTH_TEMP_C = 15.0;       // Earth's average temperature in Celsius

// allowed input ranges
const double MIN_RADIUS = 0.1,     MAX_RADIUS = 50.0;
const double MIN_TEMP   = -273.15, MAX_TEMP   = 5000.0;

// tier cutoffs (score 0-100)
const double MAIN_CHARACTER_MIN = 80.0, SIDE_QUEST_MIN = 50.0;

// habitability rules: rocky size + a temperature where water can be liquid
const double ROCKY_MIN_RADIUS = 0.5, ROCKY_MAX_RADIUS = 1.75;
const double LIQUID_MIN_TEMP = 0.0, LIQUID_MAX_TEMP = 100.0;
const double WARMABLE_MIN_TEMP = -50.0;  // colder than this, even a thick atmosphere cannot save it

// ---------- data type ----------
struct Planet {
    std::string name;
    double radius;    // Earth radii
    double tempC;     // estimated temperature in Celsius
    double score;     // 0-100, how Earth-like
    std::string tier;
};

// ---------- scoring ----------
double calcScore(const Planet& p);
std::string tierOf(double score);
std::string habitability(const Planet& p, std::string& reason);   // "YES", "MAYBE" or "NO" (+ why)
void updateScores(Planet planets[], int count);

// ---------- ranking, search, planet management ----------
void sortByScore(Planet planets[], int count);
void printRanking(const Planet planets[], int count);
int searchByName(const Planet planets[], int count, const std::string& query);
bool addPlanet(Planet planets[], int& count);
bool deletePlanet(Planet planets[], int& count);

// ---------- input (every input is validated, bad input asks again) ----------
int readInt(const std::string& prompt, int minValue, int maxValue);
std::string readName(const std::string& prompt);
bool readYesNo(const std::string& prompt);

// ---------- files and report ----------
bool savePlanets(const std::string& filename, const Planet planets[], int count);
int loadPlanets(const std::string& filename, Planet planets[]);    // -1 = file not found
bool exportHtml(const std::string& filename, const Planet planets[], int count);

#endif
