#include "ToricTopology.h"

int ToricTopology::countAliveNeighbors(const Grid& grid, int row, int col) const {
    const int rows = grid.getRows();
    const int cols = grid.getCols();
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int r = (row + dr + rows) % rows;
            int c = (col + dc + cols) % cols;
            if (r == row && c == col) {
                continue;
            }
            if (grid.getCell(r, c).isAlive()) {
                ++count;
            }
        }
    }
    return count;
}
