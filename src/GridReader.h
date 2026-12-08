#pragma once

#include <istream>
#include <string>

#include "Grid.h"

class GridReader {
public:
    Grid load(const std::string& path) const;
    Grid parse(std::istream& in) const;
};
