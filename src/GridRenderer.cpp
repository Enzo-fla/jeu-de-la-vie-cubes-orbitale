#include "GridRenderer.h"

#include <algorithm>
#include <cmath>

namespace {

const float MARGIN = 14.0f;

struct Layout {
    float cell;
    float originX;
    float originY;
};

Layout computeLayout(const Grid& grid, const Viewport& viewport) {
    const float availableWidth = viewport.width - 2.0f * MARGIN;
    const float availableHeight = viewport.height - 2.0f * MARGIN;
    const float cell = std::max(1.0f, std::floor(std::min(availableWidth / static_cast<float>(grid.getCols()),
                                                            availableHeight / static_cast<float>(grid.getRows()))));
    return {cell, viewport.x + (viewport.width - cell * static_cast<float>(grid.getCols())) / 2.0f,
            viewport.y + (viewport.height - cell * static_cast<float>(grid.getRows())) / 2.0f};
}

}

std::string GridRenderer::name() const {
    return "2D";
}

bool GridRenderer::pickCell(const Viewport& viewport, const Grid& grid, int x, int y, int& row, int& col) const {
    const Layout layout = computeLayout(grid, viewport);
    col = static_cast<int>(std::floor((static_cast<float>(x) - layout.originX) / layout.cell));
    row = static_cast<int>(std::floor((static_cast<float>(y) - layout.originY) / layout.cell));
    return row >= 0 && row < grid.getRows() && col >= 0 && col < grid.getCols();
}

void GridRenderer::draw(sf::RenderTarget& target, const Grid& grid, const Viewport& viewport,
                        const RenderOptions& options) const {
    const Layout layout = computeLayout(grid, viewport);
    const float width = layout.cell * static_cast<float>(grid.getCols());
    const float height = layout.cell * static_cast<float>(grid.getRows());

    sf::VertexArray board(trianglesPrimitive());
    appendRect(board, layout.originX, layout.originY, width, height, sf::Color(15, 12, 26));
    if (options.gridLines && layout.cell >= 4.0f) {
        const sf::Color line(44, 34, 78);
        for (int c = 0; c <= grid.getCols(); ++c) {
            appendRect(board, layout.originX + static_cast<float>(c) * layout.cell - 0.5f, layout.originY, 1.0f, height, line);
        }
        for (int r = 0; r <= grid.getRows(); ++r) {
            appendRect(board, layout.originX, layout.originY + static_cast<float>(r) * layout.cell - 0.5f, width, 1.0f, line);
        }
    }
    target.draw(board);

    sf::VertexArray glow(trianglesPrimitive());
    sf::VertexArray cells(trianglesPrimitive());
    const float pad = layout.cell >= 4.0f ? 1.0f : 0.0f;
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            const Cell& cell = grid.getCell(r, c);
            if (!cell.isAlive() && !cell.isObstacle()) {
                continue;
            }
            const float x = layout.originX + static_cast<float>(c) * layout.cell;
            const float y = layout.originY + static_cast<float>(r) * layout.cell;
            sf::Color color(196, 181, 253);
            if (cell.isObstacle()) {
                color = cell.isAlive() ? sf::Color(244, 114, 182) : sf::Color(96, 96, 120);
            } else if (layout.cell >= 6.0f) {
                appendRect(glow, x - 2.0f, y - 2.0f, layout.cell + 4.0f, layout.cell + 4.0f, sf::Color(139, 92, 246, 60));
            }
            appendRect(cells, x + pad, y + pad, layout.cell - 2.0f * pad, layout.cell - 2.0f * pad, color);
        }
    }
    target.draw(glow);
    target.draw(cells);
}
