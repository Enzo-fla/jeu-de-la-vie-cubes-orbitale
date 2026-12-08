#include "BoundedTopology.h"

int BoundedTopology::countAliveNeighbors(const Grid& grid, int row, int col) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int r = row + dr;
            int c = col + dc;
            if (r < 0 || r >= grid.getRows() || c < 0 || c >= grid.getCols()) {
                continue;
            }
            if (grid.getCell(r, c).isAlive()) {
                ++count;
            }
        }
    }
    return count;
}
