#pragma once

#include "CellState.h"

class StateFactory {
public:
    static StatePtr alive();
    static StatePtr dead();
    static StatePtr obstacle(bool alive);
    static StatePtr fromSymbol(char symbol);
};
