#pragma once

#include "Rule.h"

class ConwayRule : public Rule {
public:
    StatePtr nextState(const Cell& cell, int aliveNeighbors) const override;
};
