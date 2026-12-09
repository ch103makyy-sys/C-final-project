// SaveFile.h
// Saves the game between waves and loads it again (FILE INPUT and OUTPUT).
#ifndef SAVEFILE_H
#define SAVEFILE_H

#include "constants.h"

struct SavedTower {
    int row;
    int col;
    int type;      // 0 arrow, 1 cannon, 2 frost, 3 sniper
    int level;
};

struct SaveData {
    int levelNumber;
    int finishedWaves;
    int gold;
    int lives;
    int score;
    int towerCount;
    SavedTower towers[map_rows * map_cols];   // at most one tower per square
};

class SaveFile {
public:
    static bool Save(const SaveData& data);
    static bool Load(SaveData& data);
    static bool Exists();
    static void Delete();
};

#endif