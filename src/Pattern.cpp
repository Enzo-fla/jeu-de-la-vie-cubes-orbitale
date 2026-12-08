#include "Pattern.h"

#include <stdexcept>
#include <utility>

Pattern::Pattern(std::string name, std::vector<std::string> rows) : name_(std::move(name)), rows_(std::move(rows)) {
    if (rows_.empty() || rows_[0].empty()) {
        throw std::invalid_argument("Motif vide");
    }
    for (const std::string& row : rows_) {
        if (row.size() != rows_[0].size()) {
            throw std::invalid_argument("Les lignes du motif n'ont pas la meme longueur");
        }
        for (char c : row) {
            if (c != '#' && c != '.') {
                throw std::invalid_argument("Caractere de motif invalide");
            }
        }
    }
}

const std::string& Pattern::getName() const {
    return name_;
}

int Pattern::getRows() const {
    return static_cast<int>(rows_.size());
}

int Pattern::getCols() const {
    return static_cast<int>(rows_[0].size());
}

bool Pattern::isAlive(int row, int col) const {
    return rows_.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)) == '#';
}
