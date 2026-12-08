#pragma once

#include <string>
#include <vector>

class Pattern {
public:
    Pattern(std::string name, std::vector<std::string> rows);

    const std::string& getName() const;
    int getRows() const;
    int getCols() const;
    bool isAlive(int row, int col) const;

private:
    std::string name_;
    std::vector<std::string> rows_;
};
