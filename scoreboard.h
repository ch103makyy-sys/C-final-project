// ScoreBoard.h
// The top 10 high scores, saved in data/scores.txt (FILE INPUT and OUTPUT).
// Each line of the file:  name score level
#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <string>
#include "constants.h"

struct ScoreEntry {
    std::string name;
    int score;
    int level;
};

class ScoreBoard {
public:
    ScoreBoard();

    void Load();                          // read data/scores.txt
    bool Save() const;                    // write data/scores.txt
    bool IsHighScore(int score) const;    // good enough for the top 10?
    void Add(const std::string& name, int score, int level);

    int GetCount() const { return count; }
    const ScoreEntry& GetEntry(int index) const { return entries[index]; }

private:
    ScoreEntry entries[max_scores];   // always sorted, best score first
    int count;                        // how many entries are used (0 to 10)
};

#endif