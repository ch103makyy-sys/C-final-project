// Level.cpp
#include "level.h"
#include <fstream>     // std::ifstream - reading files
#include <sstream>     // std::stringstream - splitting a line into words

Level::Level() {
    name = "";
    startGold = 0;
    startLives = 0;
    waveCount = 0;
}

// Turns a word like "FAST" into enemy_fast. Returns false for unknown words.
// "static" = this helper is only visible inside Level.cpp.
static bool WordToEnemyType(const std::string& word, EnemyType& type) {
    if (word == "NORMAL") type = enemy_normal;
    else if (word == "FAST") type = enemy_fast;
    else if (word == "TANK") type = enemy_tank;
    else if (word == "BOSS") type = enemy_boss;
    else return false;
    return true;
}

bool Level::Load(int levelNumber, std::string& error) {
    name = "";              // forget any level that was loaded before
    startGold = 0;
    startLives = 0;
    waveCount = 0;
    std::string fileName = "data/levels/level" + std::to_string(levelNumber) + ".txt";
    std::ifstream file(fileName);
    if (!file.is_open()) {
        error = "cannot open " + fileName;
        return false;
    }

    std::string mapRows[map_rows];
    int rowCount = 0;
    bool readingMap = false;
    std::string line;

    while (std::getline(file, line)) {                           // one line at a time
                // remove invisible characters at the end of the line: Windows line ends (\r), spaces, tabs
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }

        // Inside MAP ... END: every line is a map row
        if (readingMap) {
            if (line == "END") {
                readingMap = false;
            } else if (rowCount < map_rows) {
                mapRows[rowCount] = line;
                rowCount++;
            } else {
                error = "map has more than 12 rows";
                return false;
            }
            continue;
        }

        // Outside the map: the first word says what the line is
        std::stringstream words(line);
        std::string keyword;
        words >> keyword;
        if (keyword.empty() || keyword[0] == '#') continue;   // empty line or comment

        if (keyword == "NAME") {
            std::getline(words >> std::ws, name);              // rest of the line, spaces included
        } else if (keyword == "GOLD") {
            words >> startGold;
        } else if (keyword == "LIVES") {
            words >> startLives;
        } else if (keyword == "MAP") {
            readingMap = true;
        } else if (keyword == "WAVE") {
            if (!ReadWaveLine(line, error)) return false;
        } else {
            error = "unknown word '" + keyword + "' in " + fileName;
            return false;
        }
    }

    if (rowCount != map_rows) {
        error = "map must have 12 rows";
        return false;
    }
    if (startGold <= 0 || startLives <= 0 || waveCount == 0) {
        error = "level needs GOLD, LIVES and at least one WAVE";
        return false;
    }
    return map.Build(mapRows, error);                          // Map checks the grid itself
}

// Reads a line like:  WAVE NORMAL 6 0.9 FAST 6 0.5
bool Level::ReadWaveLine(const std::string& line, std::string& error) {
    if (waveCount >= max_waves) {
        error = "too many waves (max 20)";
        return false;
    }
    std::stringstream words(line);
    std::string skip;
    words >> skip;                           // throw away the word "WAVE"

    EnemyWave& wave = waves[waveCount];      // & = change the real array element
    wave.groupCount = 0;
    std::string typeWord;
    while (words >> typeWord) {
        if (wave.groupCount >= max_groups) {
            error = "too many groups in one wave (max 5)";
            return false;
        }
        EnemyGroup& group = wave.groups[wave.groupCount];
        if (!WordToEnemyType(typeWord, group.type)) {
            error = "unknown enemy type '" + typeWord + "'";
            return false;
        }
        if (!(words >> group.count >> group.interval) || group.count <= 0 || group.interval < 0.05f) {
            error = "wrong numbers after " + typeWord;
            return false;
        }
        wave.groupCount++;
    }
    if (wave.groupCount == 0) {
        error = "empty WAVE line";
        return false;
    }
    waveCount++;
    return true;
}