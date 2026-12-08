#include "GridReader.h"

#include <fstream>
#include <stdexcept>

#include "StateFactory.h"

namespace {
const int MAX_DIMENSION = 10000;
}

Grid GridReader::load(const std::string& path) const {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
    }
    return parse(file);
}

Grid GridReader::parse(std::istream& in) const {
    int rows = 0;
    int cols = 0;
    if (!(in >> rows >> cols) || rows <= 0 || cols <= 0 || rows > MAX_DIMENSION || cols > MAX_DIMENSION) {
        throw std::runtime_error("Dimensions de grille invalides sur la premiere ligne");
    }
    Grid grid(rows, cols);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::string token;
            if (!(in >> token) || token.size() != 1) {
                throw std::runtime_error("Valeur manquante ou invalide a la ligne " + std::to_string(r + 1) +
                                         ", colonne " + std::to_string(c + 1));
            }
            grid.setState(r, c, StateFactory::fromSymbol(token[0]));
        }
    }
    return grid;
}
