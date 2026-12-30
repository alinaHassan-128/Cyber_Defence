#include "Path.hpp"
#include "GameConfig.hpp"
#include <algorithm>
using namespace std;

// each level has its own route, given as corners (col, row) from the start to the server
Path::Path(int levelNumber) {
    if (levelNumber == 2) {
        int cols[] = {0, 4, 4, 9, 9, 13, 13, 15};
        int rows[] = {2, 2, 9, 9, 2,  2,  6,  6};
        buildRoute(cols, rows, 8);
    } else {
        int cols[] = {0, 3, 3, 7, 7, 11, 11, 15};
        int rows[] = {5, 5, 1, 1, 8,  8,  4,  4};
        buildRoute(cols, rows, 8);
    }
}

// the same work for every level: store the corners, convert them to pixels, add up the length
void Path::buildRoute(const int cols[], const int rows[], int count) {
    for (int i = 0; i < count; i++) {
        cornerCols.push_back(cols[i]);                    // stored as a tile: the column
        cornerRows.push_back(rows[i]);                    // stored as a tile: the row
        points.push_back(tileCenter(cols[i], rows[i]));   // stored as a pixel position
    }

    // total length = add up the distance between each pair of corners
    // (size is converted to int because it is unsigned, and comparing it with an int gives a warning)
    totalLength = 0;
    for (int i = 1; i < (int)points.size(); i++) {
        totalLength += points[i - 1].distanceTo(points[i]);
    }
}

Position Path::tileCenter(int col, int row) const { // convert a tile to its pixel in centre.
    float tile = GameConfig::TILE_SIZE;
    float x = col * tile + tile / 2;  // col * tile is the tile's left edge, + tile/2 moves it to the middle
    float y = GameConfig::TOP_BAR_HEIGHT + row * tile + tile / 2;
    return Position(x, y);
}

Position Path::pointAt(float distance) const { //makes attack move
    for (int i = 1; i < (int)points.size(); i++) {
        float piece = points[i - 1].distanceTo(points[i]);

        if (distance <= piece) {
            // it's on this piece: move `distance` pixels from the start of it
            return points[i - 1] + (points[i] - points[i - 1]) * (distance / piece);
        }
        distance = distance - piece;   // it's further: skip this piece
    }
    return points.back();   // reached the end (the server)
}

float Path::length() const {
    return totalLength;
}

bool Path::isOnPath(int col, int row) const {
    // Each piece is a straight line, so a tile is on it if it's between the two corners
    for (int i = 1; i < (int)cornerCols.size(); i++) {
        int minCol = min(cornerCols[i - 1], cornerCols[i]);
        int maxCol = max(cornerCols[i - 1], cornerCols[i]);
        int minRow = min(cornerRows[i - 1], cornerRows[i]);
        int maxRow = max(cornerRows[i - 1], cornerRows[i]);

        if (col >= minCol && col <= maxCol && row >= minRow && row <= maxRow) {
            return true;
        }
    }
    return false;
}


// does three checks for placing defence tool as they can only be placed on open tiles next to path
// not on path itself:
// 1: Off the map : not buildable
// 2: On the path : not buildable
// 3: Look at the 3×3 block of tiles around it. 
// If any one is on the path, the tile touches the path, so it’s buildable.
bool Path::isBuildable(int col, int row) const {
    if (col < 0 || row < 0 || col >= COLS || row >= ROWS) return false;   // off the map
    if (isOnPath(col, row)) return false;                                // on the cable

    // Check the 8 tiles around it: is any of them part of the path?
    for (int c = col - 1; c <= col + 1; c++) {
        for (int r = row - 1; r <= row + 1; r++) {
            if (isOnPath(c, r)) return true;
        }
    }
    return false;
}