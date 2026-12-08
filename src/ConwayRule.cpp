#include "ConwayRule.h"

#include "StateFactory.h"

StatePtr ConwayRule::nextState(const Cell& cell, int aliveNeighbors) const {
    if (cell.isObstacle()) {
        return cell.getStatePtr();
    }
    if (cell.isAlive()) {
        return (aliveNeighbors == 2 || aliveNeighbors == 3) ? StateFactory::alive() : StateFactory::dead();
    }
    return aliveNeighbors == 3 ? StateFactory::alive() : StateFactory::dead();
}
