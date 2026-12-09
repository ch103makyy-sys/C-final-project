#ifndef LEVEL_H
#define LEVEL_H

#include <string>
#include "constants.h"
#include "map.h"

//create struct for enemy group 
struct EnemyGroup {
    EnemyType type;
    int count; 
    float interval;
};

//one wave up to max-groups groups that come one at a time but its called enemywave because raylib already has wave
struct EnemyWave {
    EnemyGroup groups[max_groups];
    int groupCount;
};

class Level {
public:
    Level();
    bool Load(int levelNumber, std::string& error);
    const std::string& GetName() const { return name; }
    int GetStartGold() const { return startGold; }
    int GetStartLives() const { return startLives; }
    const Map* GetMap() const { return &map; }
    int GetWaveCount() const { return waveCount; }
    const EnemyWave& GetWave(int index) const { return waves[index]; }

private:
    bool ReadWaveLine(const std::string& line, std::string& error);
    std::string name;
    int startGold;
    int startLives;
    Map map;
    EnemyWave waves[max_waves];
    int waveCount;
};

#endif