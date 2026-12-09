// Map.h
// The 20 x 12 grid of the battlefield and the path the enemies walk on.
// Tile letters:  . grass   # path   S start   E exit   T tree   ~ water
#ifndef MAP_H
#define MAP_H

#include <string>
#include "raylib.h"
#include "constants.h"

class Map {
public:
    Map();

    // Copies the 12 text rows into the grid and finds the path.
    // Returns false and writes a message into "error" if the map is wrong.
    bool Build(const std::string rows[map_rows], std::string& error);
    void Draw() const;

    bool CanBuildOn(int row, int col) const;
    Vector2 GetCellCenter(int row, int col) const;
    bool GetCellAt(Vector2 point, int& row, int& col) const;

    int GetPathLength() const { return pathLength; }
    Vector2 GetPathPoint(int index) const { return path[index]; }

private:
    bool FindPath(std::string& error);
    bool IsInside(int row, int col) const;
    bool IsWalkable(int row, int col) const;
    void DrawTile(int row, int col) const;

    char tiles[map_rows][map_cols];   // the grid: tiles[row][col]
    Vector2 path[max_path_points];    // centre of every path square, S to E
    int pathLength;                   // how many points are in "path"
};

#endif