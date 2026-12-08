#pragma once

#include "Game.h"

class Runner {
public:
    virtual ~Runner() = default;
    virtual void run(Game& game) = 0;
};
