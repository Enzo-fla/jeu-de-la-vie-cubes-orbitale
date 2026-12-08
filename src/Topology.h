#pragma once

#include "Grid.h"

class Topology {
public:
    virtual ~Topology() = default;
    virtual int countAliveNeighbors(const Grid& grid, int row, int col) const = 0;
};
