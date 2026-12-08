#pragma once

#include <memory>

#include "Grid.h"
#include "Topology.h"

class GameTester {
public:
    bool checkGrid(const Grid& initial, const Grid& expected, int iterations,
                   std::shared_ptr<const Topology> topology = nullptr) const;
};
