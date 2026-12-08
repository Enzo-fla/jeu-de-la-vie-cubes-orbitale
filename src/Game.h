#pragma once

#include <memory>

#include "Grid.h"
#include "Pattern.h"
#include "Rule.h"
#include "Topology.h"

class Game {
public:
    Game(Grid grid, std::shared_ptr<const Rule> rule, std::shared_ptr<const Topology> topology);

    void step();
    bool hasEvolved() const;
    const Grid& getGrid() const;
    int getIteration() const;
    int getPopulation() const;
    double getDensity() const;

    void setCellAlive(int row, int col, bool alive);
    void place(const Pattern& pattern, int row, int col);
    void clear();
    void randomize(double density);
    void reset(Grid grid);
    void setTopology(std::shared_ptr<const Topology> topology);

private:
    Grid grid_;
    std::shared_ptr<const Rule> rule_;
    std::shared_ptr<const Topology> topology_;
    int iteration_;
    bool evolved_;
};
