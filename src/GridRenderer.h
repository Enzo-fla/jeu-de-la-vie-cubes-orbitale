#pragma once

#include "Renderer.h"

class GridRenderer : public Renderer {
public:
    void draw(sf::RenderTarget& target, const Grid& grid, const Viewport& viewport,
              const RenderOptions& options) const override;
    bool pickCell(const Viewport& viewport, const Grid& grid, int x, int y, int& row, int& col) const override;
    std::string name() const override;
};
