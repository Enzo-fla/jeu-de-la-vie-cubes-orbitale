#pragma once

#include <SFML/Graphics.hpp>
#include <string>

struct UiEvent {
    enum Type { None, Closed, KeyPressed, MousePressed, MouseReleased, MouseMoved, WheelScrolled };

    Type type = None;
    sf::Keyboard::Key key = sf::Keyboard::Key::Unknown;
    sf::Mouse::Button button = sf::Mouse::Button::Left;
    int x = 0;
    int y = 0;
    float delta = 0.0f;
};

bool pollUiEvent(sf::RenderWindow& window, UiEvent& event);
sf::VideoMode makeVideoMode(unsigned int width, unsigned int height);
sf::PrimitiveType trianglesPrimitive();
bool loadFontFromFile(sf::Font& font, const std::string& path);
sf::Text makeText(const sf::Font& font, const std::string& utf8, unsigned int size);
float textWidth(const sf::Text& text);

inline void appendRect(sf::VertexArray& array, float x, float y, float w, float h, const sf::Color& color) {
    const sf::Vector2f a(x, y);
    const sf::Vector2f b(x + w, y);
    const sf::Vector2f c(x + w, y + h);
    const sf::Vector2f d(x, y + h);
    array.append(sf::Vertex{a, color});
    array.append(sf::Vertex{b, color});
    array.append(sf::Vertex{c, color});
    array.append(sf::Vertex{a, color});
    array.append(sf::Vertex{c, color});
    array.append(sf::Vertex{d, color});
}
