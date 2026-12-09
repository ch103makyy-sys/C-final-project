// Map.cpp
// The battlefield grid: reading the rows, finding the path, converting
// between squares and pixels, and drawing.
#include "map.h"

// ---------------------------------------------------------------- constructor

// Start with an all-grass map and an empty path.
Map::Map() {
    pathLength = 0;
    for (int r = 0; r < map_rows; r++) {
        for (int c = 0; c < map_cols; c++) {
            tiles[r][c] = '.';
        }
    }
}

// ---------------------------------------------------------------- building the map

// Copies the 12 text rows into the grid (checking each one), then finds the path.
bool Map::Build(const std::string rows[map_rows], std::string& error) {
    const std::string allowed = ".#SET~";
    for (int r = 0; r < map_rows; r++) {
        if ((int)rows[r].size() != map_cols) {
            error = "map row " + std::to_string(r + 1) + " must have 20 characters";
            return false;
        }
        for (int c = 0; c < map_cols; c++) {
            char ch = rows[r][c];
            if (allowed.find(ch) == std::string::npos) {   // npos means "not found"
                error = "unknown map character in row " + std::to_string(r + 1);
                return false;
            }
            tiles[r][c] = ch;
        }
    }
    return FindPath(error);
}

bool Map::IsInside(int row, int col) const {
    return row >= 0 && row < map_rows && col >= 0 && col < map_cols;
}

// Enemies can walk on path squares and on the exit.
bool Map::IsWalkable(int row, int col) const {
    return IsInside(row, col) && (tiles[row][col] == '#' || tiles[row][col] == 'E');
}

// PATH FINDING
// Start at 'S'. At every step look at the 4 neighbours (up, down, left, right)
// and go to the ONE walkable square we have not visited yet. Stop at 'E'.
// No way forward = the path is broken. Two ways = the path splits.
bool Map::FindPath(std::string& error) {
    // 1. Find the start square
    int row = -1;
    int col = -1;
    for (int r = 0; r < map_rows; r++) {
        for (int c = 0; c < map_cols; c++) {
            if (tiles[r][c] == 'S') {
                row = r;
                col = c;
            }
        }
    }
    if (row == -1) {
        error = "map has no start tile 'S'";
        return false;
    }

    // 2. Walk along the path
    bool visited[map_rows][map_cols] = {};   // {} sets everything to false
    const int dRow[4] = {-1, 1, 0, 0};       // up, down, left, right
    const int dCol[4] = {0, 0, -1, 1};
    pathLength = 0;

    while (true) {
        visited[row][col] = true;
        path[pathLength] = GetCellCenter(row, col);   // remember this point
        pathLength++;
        if (tiles[row][col] == 'E') {
            return true;                              // reached the exit
        }

        // Count the unvisited walkable neighbours
        int options = 0;
        int nextRow = 0;
        int nextCol = 0;
        for (int d = 0; d < 4; d++) {
            int r = row + dRow[d];
            int c = col + dCol[d];
            if (IsWalkable(r, c) && !visited[r][c]) {
                options++;
                nextRow = r;
                nextCol = c;
            }
        }
        if (options != 1) {
            error = (options == 0 ? "path is broken" : "path splits");
            error += " at row " + std::to_string(row + 1) + ", column " + std::to_string(col + 1);
            return false;
        }
        row = nextRow;    // step forward
        col = nextCol;
    }
}

// ---------------------------------------------------------------- squares and pixels

bool Map::CanBuildOn(int row, int col) const {
    return IsInside(row, col) && tiles[row][col] == '.';
}

// Middle of a square, in pixels. The map starts below the 48 px top bar.
Vector2 Map::GetCellCenter(int row, int col) const {
    Vector2 center;
    center.x = col * tile_size + tile_size / 2.0f;
    center.y = top_bar_height + row * tile_size + tile_size / 2.0f;
    return center;
}

// Which square is at this pixel? (used for mouse clicks)
bool Map::GetCellAt(Vector2 point, int& row, int& col) const {
    if (point.x < 0 || point.x >= panel_x || point.y < top_bar_height) {
        return false;            // clicked the top bar or the side panel
    }
    col = (int)point.x / tile_size;
    row = ((int)point.y - top_bar_height) / tile_size;
    return IsInside(row, col);
}

// ---------------------------------------------------------------- drawing

void Map::Draw() const {
    for (int r = 0; r < map_rows; r++) {
        for (int c = 0; c < map_cols; c++) {
            DrawTile(r, c);
        }
    }
}

void Map::DrawTile(int row, int col) const {
    int x = col * tile_size;
    int y = top_bar_height + row * tile_size;
    Vector2 center = GetCellCenter(row, col);
    // two greens in a checkerboard pattern
    Color grass = ((row + col) % 2 == 0) ? Color{96, 160, 72, 255} : Color{88, 150, 66, 255};
    Color sand = {205, 180, 130, 255};
    char tile = tiles[row][col];

    // background colour of the square
    if (tile == '#' || tile == 'S' || tile == 'E') {
        DrawRectangle(x, y, tile_size, tile_size, sand);
    } else if (tile == '~') {
        DrawRectangle(x, y, tile_size, tile_size, Color{60, 120, 200, 255});
    } else {
        DrawRectangle(x, y, tile_size, tile_size, grass);
    }

    // extra drawing on top for special squares
    if (tile == 'T') {
        DrawCircleV(center, 15, DARKGREEN);
    } else if (tile == 'S') {
        DrawCircleV(center, 16, DARKGREEN);
        DrawText("IN", x + 16, y + 17, 14, WHITE);
    } else if (tile == 'E') {
        DrawRectangle(x + 8, y + 8, 32, 32, MAROON);
        DrawText("OUT", x + 11, y + 17, 14, WHITE);
    }
    DrawRectangleLines(x, y, tile_size, tile_size, Fade(BLACK, 0.08f));   // faint grid line
}