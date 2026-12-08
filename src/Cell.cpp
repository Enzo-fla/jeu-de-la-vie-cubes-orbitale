#include "Cell.h"

#include <stdexcept>
#include <utility>

#include "StateFactory.h"

Cell::Cell() : state_(StateFactory::dead()) {}

Cell::Cell(StatePtr state) : state_(std::move(state)) {
    if (!state_) {
        throw std::invalid_argument("Etat de cellule nul");
    }
}

const CellState& Cell::getState() const {
    return *state_;
}

StatePtr Cell::getStatePtr() const {
    return state_;
}

void Cell::setState(StatePtr state) {
    if (!state) {
        throw std::invalid_argument("Etat de cellule nul");
    }
    state_ = std::move(state);
}

bool Cell::isAlive() const {
    return state_->isAlive();
}

bool Cell::isObstacle() const {
    return state_->isObstacle();
}
