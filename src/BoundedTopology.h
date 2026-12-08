#pragma once

#include "Topology.h"

class BoundedTopology : public Topology {
public:
    int countAliveNeighbors(const Grid& grid, int row, int col) const override;
};
