// SaveFile.cpp
// File format (plain text):
//   levelNumber finishedWaves gold lives score
//   towerCount
//   row col type level     <- one line per tower
#include "savefile.h"
#include <cstdio>      // std::remove - deletes a file
#include <fstream>

// FILE OUTPUT
bool SaveFile::Save(const SaveData& data) {
    std::ofstream file(save_file);
    if (!file.is_open()) return false;
    file << data.levelNumber << " " << data.finishedWaves << " " << data.gold << " "
         << data.lives << " " << data.score << "\n";
    file << data.towerCount << "\n";
    for (int i = 0; i < data.towerCount; i++) {
        const SavedTower& t = data.towers[i];
        file << t.row << " " << t.col << " " << t.type << " " << t.level << "\n";
    }
    return true;
}

// FILE INPUT - reads in exactly the same order as Save writes
bool SaveFile::Load(SaveData& data) {
    std::ifstream file(save_file);
    if (!file.is_open()) return false;
    file >> data.levelNumber >> data.finishedWaves >> data.gold >> data.lives >> data.score;
    file >> data.towerCount;
    if (!file || data.towerCount < 0 || data.towerCount > map_rows * map_cols) {
        return false;                        // file is damaged
    }
    for (int i = 0; i < data.towerCount; i++) {
        SavedTower& t = data.towers[i];
        file >> t.row >> t.col >> t.type >> t.level;
    }
    return !file.fail();                     // false if the file was cut off
}

bool SaveFile::Exists() {
    std::ifstream file(save_file);
    return file.is_open();
}

void SaveFile::Delete() {
    std::remove(save_file);
}