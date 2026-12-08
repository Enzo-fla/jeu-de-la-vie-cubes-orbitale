#pragma once

#include "CellState.h"

class Cell {
public:
    Cell();
    explicit Cell(StatePtr state);

    const CellState& getState() const;
    StatePtr getStatePtr() const;
    void setState(StatePtr state);
    bool isAlive() const;
    bool isObstacle() const;

private:
    StatePtr state_;
};
