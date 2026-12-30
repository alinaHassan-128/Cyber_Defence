// Path is the cable route from the internet to the Core Server. It has 3 jobs:
// 1: it turns "this attack has walked this many pixels" into a position on the screen
// 2: it tells how long the whole route is, so an attack knows when it has arrived
// 3: it tells whether a tile is allowed to hold a defence tool or not
// tiles are grid squares (col, row) whereas pixels are screen positions (x, y); one tile is 60 pixels wide.
// Each level has its own route.

#ifndef PATH_HPP
#define PATH_HPP
#include "Position.hpp"
#include <vector>

class Path {
    private:
        std::vector<int> cornerCols;     // the turning points of the cable, in tiles
        std::vector<int> cornerRows;     // row of each turning point
        std::vector<Position> points;    // the same turning points converted to pixels
        float totalLength;               // length of the whole route in pixels

        void buildRoute(const int cols[], const int rows[], int count);   // stores the corners and adds up the length

    public:
        static const int COLS = 16;      // map size in tiles
        static const int ROWS = 11;

        Path(int levelNumber);                    // builds the route for level 1 or level 2

        Position tileCenter(int col, int row) const;
        Position pointAt(float distance) const;   // where an attack is after walking this far
        float length() const;

        bool isOnPath(int col, int row) const;
        bool isBuildable(int col, int row) const; // next to the path, not on it
};

#endif