#include "Grid3DRenderer.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {

const float MIN_PITCH = -1.45f;
const float MAX_PITCH = 1.45f;
const float MIN_ZOOM = 0.3f;
const float MAX_ZOOM = 2.0f;
const float VIEW_FILL = 2.1f;
const float YAW_KEY_STEP = 0.1f;
const float PITCH_KEY_STEP = 0.05f;
const float HALF_FOV = 0.35f;
const float NEAR_PLANE = 0.1f;
const float TILE_MARGIN = 0.045f;
const float CUBE_HEIGHT = 0.72f;
const float CUBE_GAP = 0.075f;

struct Vec3 {
    float x;
    float y;
    float z;
};

Vec3 operator+(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 operator*(const Vec3& a, float k) { return {a.x * k, a.y * k, a.z * k}; }
float dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

struct Camera {
    Vec3 position;
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    float focal;
    float centerX;
    float centerY;

    bool project(const Vec3& p, sf::Vector2f& out) const {
        const Vec3 v = p - position;
        const float depth = dot(v, forward);
        if (depth < NEAR_PLANE) {
            return false;
        }
        out = sf::Vector2f(centerX + focal * dot(v, right) / depth, centerY - focal * dot(v, up) / depth);
        return true;
    }
};

Camera makeCamera(float yaw, float pitch, float zoom, const Viewport& viewport, const Grid& grid) {
    const float tanHalf = std::tan(HALF_FOV);
    const float diagonal = std::hypot(static_cast<float>(grid.getRows()), static_cast<float>(grid.getCols()));
    const float distance = diagonal / (VIEW_FILL * tanHalf * zoom);
    const Vec3 direction = {std::sin(yaw) * std::cos(pitch), std::cos(yaw) * std::cos(pitch), std::sin(pitch)};

    Camera camera;
    camera.position = direction * distance;
    camera.forward = direction * -1.0f;
    camera.right = {std::cos(yaw), -std::sin(yaw), 0.0f};
    camera.up = cross(camera.forward, camera.right);
    camera.focal = 0.5f * std::min(viewport.width, viewport.height) / tanHalf;
    camera.centerX = viewport.x + viewport.width / 2.0f;
    camera.centerY = viewport.y + viewport.height / 2.0f;
    return camera;
}

void addLine(sf::VertexArray& array, const Camera& camera, const Vec3& a, const Vec3& b, const sf::Color& color) {
    sf::Vector2f pa;
    sf::Vector2f pb;
    if (!camera.project(a, pa) || !camera.project(b, pb)) {
        return;
    }
    const float dx = pb.x - pa.x;
    const float dy = pb.y - pa.y;
    const float length = std::sqrt(dx * dx + dy * dy);
    if (length < 0.001f) {
        return;
    }
    const float nx = -dy / length * 0.5f;
    const float ny = dx / length * 0.5f;
    const sf::Vector2f p0(pa.x + nx, pa.y + ny);
    const sf::Vector2f p1(pb.x + nx, pb.y + ny);
    const sf::Vector2f p2(pb.x - nx, pb.y - ny);
    const sf::Vector2f p3(pa.x - nx, pa.y - ny);
    array.append(sf::Vertex{p0, color});
    array.append(sf::Vertex{p1, color});
    array.append(sf::Vertex{p2, color});
    array.append(sf::Vertex{p0, color});
    array.append(sf::Vertex{p2, color});
    array.append(sf::Vertex{p3, color});
}

void addFace(sf::VertexArray& array, const Camera& camera, const Vec3& a, const Vec3& b, const Vec3& c,
             const Vec3& d, const sf::Color& color) {
    sf::Vector2f pa, pb, pc, pd;
    if (!camera.project(a, pa) || !camera.project(b, pb) || !camera.project(c, pc) || !camera.project(d, pd)) {
        return;
    }
    array.append(sf::Vertex{pa, color});
    array.append(sf::Vertex{pb, color});
    array.append(sf::Vertex{pc, color});
    array.append(sf::Vertex{pa, color});
    array.append(sf::Vertex{pc, color});
    array.append(sf::Vertex{pd, color});
}

}

Grid3DRenderer::Grid3DRenderer() : yaw_(0.6f), pitch_(0.9f), zoom_(1.0f), dragging_(false), lastX_(0), lastY_(0) {}

std::string Grid3DRenderer::name() const {
    return "3D - caméra orbitale";
}

void Grid3DRenderer::handleEvent(const UiEvent& event) {
    switch (event.type) {
        case UiEvent::MousePressed:
            if (event.button == sf::Mouse::Button::Middle) {
                dragging_ = true;
                lastX_ = event.x;
                lastY_ = event.y;
            }
            break;
        case UiEvent::MouseReleased:
            if (event.button == sf::Mouse::Button::Middle) {
                dragging_ = false;
            }
            break;
        case UiEvent::MouseMoved:
            if (dragging_) {
                yaw_ = std::remainder(yaw_ + static_cast<float>(event.x - lastX_) * 0.01f, 6.28318530718f);
                pitch_ = std::clamp(pitch_ + static_cast<float>(event.y - lastY_) * 0.005f, MIN_PITCH, MAX_PITCH);
                lastX_ = event.x;
                lastY_ = event.y;
            }
            break;
        case UiEvent::WheelScrolled:
            zoom_ = std::clamp(zoom_ * (event.delta > 0 ? 1.1f : 0.9f), MIN_ZOOM, MAX_ZOOM);
            break;
        case UiEvent::KeyPressed:
            if (event.key == sf::Keyboard::Key::Left) {
                yaw_ = std::remainder(yaw_ - YAW_KEY_STEP, 6.28318530718f);
            } else if (event.key == sf::Keyboard::Key::Right) {
                yaw_ = std::remainder(yaw_ + YAW_KEY_STEP, 6.28318530718f);
            } else if (event.key == sf::Keyboard::Key::Up) {
                pitch_ = std::clamp(pitch_ + PITCH_KEY_STEP, MIN_PITCH, MAX_PITCH);
            } else if (event.key == sf::Keyboard::Key::Down) {
                pitch_ = std::clamp(pitch_ - PITCH_KEY_STEP, MIN_PITCH, MAX_PITCH);
            }
            break;
        default:
            break;
    }
}

bool Grid3DRenderer::pickCell(const Viewport& viewport, const Grid& grid, int x, int y, int& row, int& col) const {
    const Camera camera = makeCamera(yaw_, pitch_, zoom_, viewport, grid);
    const float a = (static_cast<float>(x) - camera.centerX) / camera.focal;
    const float b = -(static_cast<float>(y) - camera.centerY) / camera.focal;
    const Vec3 ray = camera.forward + camera.right * a + camera.up * b;

    // Intersection du rayon de la souris avec le plateau (plan XY, z = 0).
    if (std::abs(ray.z) < 0.0001f) {
        return false;
    }
    const float t = -camera.position.z / ray.z;
    if (t <= 0.0f) {
        return false;
    }
    const Vec3 hit = camera.position + ray * t;
    col = static_cast<int>(std::floor(hit.x + static_cast<float>(grid.getCols()) / 2.0f));
    row = static_cast<int>(std::floor(hit.y + static_cast<float>(grid.getRows()) / 2.0f));
    return row >= 0 && row < grid.getRows() && col >= 0 && col < grid.getCols();
}

void Grid3DRenderer::draw(sf::RenderTarget& target, const Grid& grid, const Viewport& viewport,
                          const RenderOptions& options) const {
    const Camera camera = makeCamera(yaw_, pitch_, zoom_, viewport, grid);
    const float left = -static_cast<float>(grid.getCols()) / 2.0f;
    const float top = -static_cast<float>(grid.getRows()) / 2.0f;

    sf::VertexArray floor(trianglesPrimitive());
    const float right = -left;
    const float bottom = -top;
    addFace(floor, camera, {left, top, 0.0f}, {right, top, 0.0f}, {right, bottom, 0.0f}, {left, bottom, 0.0f},
            sf::Color(22, 17, 38));
    target.draw(floor);

    if (options.gridLines) {
        sf::VertexArray lines(trianglesPrimitive());
        const sf::Color lineColor(52, 40, 92);
        for (int c = 0; c <= grid.getCols(); ++c) {
            const float x = left + static_cast<float>(c);
            addLine(lines, camera, {x, top, 0.0f}, {x, bottom, 0.0f}, lineColor);
        }
        for (int r = 0; r <= grid.getRows(); ++r) {
            const float y = top + static_cast<float>(r);
            addLine(lines, camera, {left, y, 0.0f}, {right, y, 0.0f}, lineColor);
        }
        target.draw(lines);
    }

    // Les cellules vivantes et obstacles sont rendus comme de vrais volumes cubiques.
    // Le moteur de simulation reste 2D : seule leur représentation graphique a une hauteur.
    struct CubeFace {
        float depth;
        Vec3 a, b, c, d;
        sf::Color color;
    };
    std::vector<CubeFace> faces;
    const float gap = CUBE_GAP;
    const float height = CUBE_HEIGHT;

    auto addCubeFace = [&](const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d,
                           const sf::Color& color) {
        const Vec3 center = (a + b + c + d) * 0.25f;
        const float depth = dot(center - camera.position, camera.forward);
        faces.push_back({depth, a, b, c, d, color});
    };

    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            const Cell& cell = grid.getCell(r, c);
            if (!cell.isAlive() && !cell.isObstacle()) {
                continue;
            }

            const bool obstacle = cell.isObstacle();
            const sf::Color base = obstacle ? sf::Color(244, 114, 182) : sf::Color(167, 139, 250);
            const sf::Color topColor = obstacle ? sf::Color(255, 170, 210) : sf::Color(205, 190, 255);
            const sf::Color sideX = obstacle ? sf::Color(166, 68, 120) : sf::Color(105, 78, 175);
            const sf::Color sideY = obstacle ? sf::Color(195, 86, 145) : sf::Color(133, 103, 205);

            const float x0 = left + static_cast<float>(c) + gap;
            const float x1 = left + static_cast<float>(c) + 1.0f - gap;
            const float y0 = top + static_cast<float>(r) + gap;
            const float y1 = top + static_cast<float>(r) + 1.0f - gap;
            const float z0 = 0.025f;
            const float z1 = z0 + height;

            // Dessiner uniquement les faces orientées vers la caméra.
            if (camera.position.z >= z0) {
                addCubeFace({x0,y0,z1}, {x1,y0,z1}, {x1,y1,z1}, {x0,y1,z1}, topColor);
            } else {
                addCubeFace({x0,y1,z0}, {x1,y1,z0}, {x1,y0,z0}, {x0,y0,z0}, base);
            }
            if (camera.position.x < x0) {
                addCubeFace({x0,y0,z0}, {x0,y1,z0}, {x0,y1,z1}, {x0,y0,z1}, sideX);
            } else {
                addCubeFace({x1,y1,z0}, {x1,y0,z0}, {x1,y0,z1}, {x1,y1,z1}, sideX);
            }
            if (camera.position.y < y0) {
                addCubeFace({x1,y0,z0}, {x0,y0,z0}, {x0,y0,z1}, {x1,y0,z1}, sideY);
            } else {
                addCubeFace({x0,y1,z0}, {x1,y1,z0}, {x1,y1,z1}, {x0,y1,z1}, sideY);
            }
        }
    }

    // Le rendu logiciel ne dispose pas de Z-buffer : trier les faces de l'arrière vers l'avant.
    std::sort(faces.begin(), faces.end(), [](const CubeFace& a, const CubeFace& b) {
        return a.depth > b.depth;
    });
    sf::VertexArray cubeGeometry(trianglesPrimitive());
    for (const CubeFace& face : faces) {
        addFace(cubeGeometry, camera, face.a, face.b, face.c, face.d, face.color);
    }
    target.draw(cubeGeometry);
}