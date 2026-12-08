#include "Game.h"

#include <random>
#include <stdexcept>
#include <utility>

#include "StateFactory.h"

Game::Game(Grid grid, std::shared_ptr<const Rule> rule, std::shared_ptr<const Topology> topology)
    : grid_(std::move(grid)),
      rule_(std::move(rule)),
      topology_(std::move(topology)),
      iteration_(0),
      evolved_(true) {
    if (!rule_ || !topology_) {
        throw std::invalid_argument("Regle ou topologie nulle");
    }
}

void Game::step() {
    Grid next(grid_.getRows(), grid_.getCols());
    for (int r = 0; r < grid_.getRows(); ++r) {
        for (int c = 0; c < grid_.getCols(); ++c) {
            int aliveNeighbors = topology_->countAliveNeighbors(grid_, r, c);
            next.setState(r, c, rule_->nextState(grid_.getCell(r, c), aliveNeighbors));
        }
    }
    evolved_ = (next != grid_);
    grid_ = std::move(next);
    ++iteration_;
}

bool Game::hasEvolved() const {
    return evolved_;
}

const Grid& Game::getGrid() const {
    return grid_;
}

int Game::getIteration() const {
    return iteration_;
}

int Game::getPopulation() const {
    int count = 0;
    for (int r = 0; r < grid_.getRows(); ++r) {
        for (int c = 0; c < grid_.getCols(); ++c) {
            if (grid_.getCell(r, c).isAlive()) {
                ++count;
            }
        }
    }
    return count;
}

void Game::setCellAlive(int row, int col, bool alive) {
    if (row < 0 || row >= grid_.getRows() || col < 0 || col >= grid_.getCols()) {
        return;
    }
    if (grid_.getCell(row, col).isObstacle()) {
        return;
    }
    grid_.setState(row, col, alive ? StateFactory::alive() : StateFactory::dead());
    evolved_ = true;
}

void Game::place(const Pattern& pattern, int row, int col) {
    for (int r = 0; r < pattern.getRows(); ++r) {
        for (int c = 0; c < pattern.getCols(); ++c) {
            if (pattern.isAlive(r, c)) {
                setCellAlive(row + r, col + c, true);
            }
        }
    }
}

void Game::clear() {
    for (int r = 0; r < grid_.getRows(); ++r) {
        for (int c = 0; c < grid_.getCols(); ++c) {
            setCellAlive(r, c, false);
        }
    }
}

void Game::randomize(double density) {
    static std::mt19937 generator{std::random_device{}()};
    std::bernoulli_distribution alive(density);
    for (int r = 0; r < grid_.getRows(); ++r) {
        for (int c = 0; c < grid_.getCols(); ++c) {
            setCellAlive(r, c, alive(generator));
        }
    }
}

double Game::getDensity() const {
    return static_cast<double>(getPopulation()) / static_cast<double>(grid_.getRows() * grid_.getCols());
}

void Game::reset(Grid grid) {
    grid_ = std::move(grid);
    iteration_ = 0;
    evolved_ = true;
}

void Game::setTopology(std::shared_ptr<const Topology> topology) {
    if (!topology) {
        throw std::invalid_argument("Topologie nulle");
    }
    topology_ = std::move(topology);
    evolved_ = true;
}
