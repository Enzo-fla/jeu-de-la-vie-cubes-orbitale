#pragma once

#include "Renderer.h"

class Grid3DRenderer : public Renderer {
public:
    Grid3DRenderer();

    void draw(sf::RenderTarget& target, const Grid& grid, const Viewport& viewport,
              const RenderOptions& options) const override;
    bool pickCell(const Viewport& viewport, const Grid& grid, int x, int y, int& row, int& col) const override;
    void handleEvent(const UiEvent& event) override;
    std::string name() const override;

private:
    float yaw_;
    float pitch_;
    float zoom_;
    bool dragging_;
    int lastX_;
    int lastY_;
};
