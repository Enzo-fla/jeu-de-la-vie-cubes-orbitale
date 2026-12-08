#include "StateFactory.h"

#include <stdexcept>
#include <string>

StatePtr StateFactory::alive() {
    static const StatePtr instance = std::make_shared<const AliveState>();
    return instance;
}

StatePtr StateFactory::dead() {
    static const StatePtr instance = std::make_shared<const DeadState>();
    return instance;
}

StatePtr StateFactory::obstacle(bool alive) {
    static const StatePtr aliveObstacle = std::make_shared<const ObstacleState>(true);
    static const StatePtr deadObstacle = std::make_shared<const ObstacleState>(false);
    return alive ? aliveObstacle : deadObstacle;
}

StatePtr StateFactory::fromSymbol(char symbol) {
    switch (symbol) {
        case '0': return dead();
        case '1': return alive();
        case '2': return obstacle(true);
        case '3': return obstacle(false);
        default: throw std::runtime_error(std::string("Valeur de cellule invalide : ") + symbol);
    }
}
