#pragma once

#include <string>

#include "Grid.h"

class GridWriter {
public:
    void write(const Grid& grid, const std::string& path) const;
};
