#pragma once

#include <vector>

#include "Cell.h"

class Grid {
public:
    Grid(int rows, int cols);

    int getRows() const;
    int getCols() const;
    const Cell& getCell(int row, int col) const;
    void setState(int row, int col, StatePtr state);

    bool operator==(const Grid& other) const;
    bool operator!=(const Grid& other) const;

private:
    int rows_;
    int cols_;
    std::vector<std::vector<Cell>> cells_;
};
