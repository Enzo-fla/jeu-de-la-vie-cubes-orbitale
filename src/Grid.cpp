#include "Grid.h"

#include <stdexcept>
#include <utility>

Grid::Grid(int rows, int cols) : rows_(rows), cols_(cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Dimensions de grille invalides");
    }
    cells_.assign(static_cast<std::size_t>(rows), std::vector<Cell>(static_cast<std::size_t>(cols)));
}

int Grid::getRows() const {
    return rows_;
}

int Grid::getCols() const {
    return cols_;
}

const Cell& Grid::getCell(int row, int col) const {
    return cells_.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col));
}

void Grid::setState(int row, int col, StatePtr state) {
    cells_.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)).setState(std::move(state));
}

bool Grid::operator==(const Grid& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        return false;
    }
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (getCell(r, c).getState().symbol() != other.getCell(r, c).getState().symbol()) {
                return false;
            }
        }
    }
    return true;
}

bool Grid::operator!=(const Grid& other) const {
    return !(*this == other);
}
