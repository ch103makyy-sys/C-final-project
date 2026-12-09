// ScoreBoard.cpp
#include "scoreboard.h"
#include <fstream>

ScoreBoard::ScoreBoard() {
    count = 0;
}

// FILE INPUT: read every "name score level" line and add it.
void ScoreBoard::Load() {
    count = 0;
    std::ifstream file(score_file);
    if (!file.is_open()) return;        // first time playing: no file yet

    std::string name;
    int score;
    int level;
    while (file >> name >> score >> level) {   // stops at the end or at a broken line
        Add(name, score, level);
    }
}

// FILE OUTPUT: write every entry on its own line.
bool ScoreBoard::Save() const {
    std::ofstream file(score_file);     // creates the file or overwrites the old one
    if (!file.is_open()) return false;
    for (int i = 0; i < count; i++) {
        file << entries[i].name << " " << entries[i].score << " " << entries[i].level << "\n";
    }
    return true;
}

bool ScoreBoard::IsHighScore(int score) const {
    if (score <= 0) return false;
    if (count < max_scores) return true;        // table not full: always fits
    return score > entries[count - 1].score;    // must beat 10th place
}

// Insert so the array stays sorted (like insertion sort).
void ScoreBoard::Add(const std::string& name, int score, int level) {
    if (!IsHighScore(score)) return;
    if (count < max_scores) count++;

    int i = count - 1;
    while (i > 0 && entries[i - 1].score < score) {
        entries[i] = entries[i - 1];    // move a worse score one place down
        i--;
    }
    entries[i].name = name;             // write the new score into the gap
    entries[i].score = score;
    entries[i].level = level;
}