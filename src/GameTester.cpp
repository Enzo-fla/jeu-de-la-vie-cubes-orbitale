#include "GameTester.h"

#include <utility>

#include "BoundedTopology.h"
#include "ConwayRule.h"
#include "Game.h"

bool GameTester::checkGrid(const Grid& initial, const Grid& expected, int iterations,
                           std::shared_ptr<const Topology> topology) const {
    if (!topology) {
        topology = std::make_shared<const BoundedTopology>();
    }
    Game game(initial, std::make_shared<const ConwayRule>(), std::move(topology));
    for (int i = 0; i < iterations; ++i) {
        game.step();
    }
    return game.getGrid() == expected;
}
