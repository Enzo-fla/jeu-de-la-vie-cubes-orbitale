#pragma once

#include <string>

#include "Grid.h"
#include "SfmlCompat.h"
#include "Viewport.h"

class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void draw(sf::RenderTarget& target, const Grid& grid, const Viewport& viewport,
                      const RenderOptions& options) const = 0;
    virtual bool pickCell(const Viewport& viewport, const Grid& grid, int x, int y, int& row, int& col) const = 0;
    virtual void handleEvent(const UiEvent&) {}
    virtual std::string name() const = 0;
};
