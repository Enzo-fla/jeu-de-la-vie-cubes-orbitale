#pragma once

#include "Cell.h"
#include "CellState.h"

class Rule {
public:
    virtual ~Rule() = default;
    virtual StatePtr nextState(const Cell& cell, int aliveNeighbors) const = 0;
};
