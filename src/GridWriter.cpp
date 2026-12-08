#include "GridWriter.h"

#include <fstream>
#include <stdexcept>

void GridWriter::write(const Grid& grid, const std::string& path) const {
    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + path);
    }
    file << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (c > 0) {
                file << ' ';
            }
            file << grid.getCell(r, c).getState().symbol();
        }
        file << '\n';
    }
}
