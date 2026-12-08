#include "SfmlCompat.h"

#if SFML_VERSION_MAJOR >= 3

#include <optional>

bool pollUiEvent(sf::RenderWindow& window, UiEvent& out) {
    while (true) {
        const std::optional<sf::Event> event = window.pollEvent();
        if (!event) {
            return false;
        }
        out = UiEvent();
        if (event->is<sf::Event::Closed>()) {
            out.type = UiEvent::Closed;
            return true;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            out.type = UiEvent::KeyPressed;
            out.key = key->code;
            return true;
        }
        if (const auto* pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            out.type = UiEvent::MousePressed;
            out.button = pressed->button;
            out.x = pressed->position.x;
            out.y = pressed->position.y;
            return true;
        }
        if (const auto* released = event->getIf<sf::Event::MouseButtonReleased>()) {
            out.type = UiEvent::MouseReleased;
            out.button = released->button;
            out.x = released->position.x;
            out.y = released->position.y;
            return true;
        }
        if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
            out.type = UiEvent::MouseMoved;
            out.x = moved->position.x;
            out.y = moved->position.y;
            return true;
        }
        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            out.type = UiEvent::WheelScrolled;
            out.delta = wheel->delta;
            return true;
        }
    }
}

sf::VideoMode makeVideoMode(unsigned int width, unsigned int height) {
    return sf::VideoMode(sf::Vector2u(width, height));
}

sf::PrimitiveType trianglesPrimitive() {
    return sf::PrimitiveType::Triangles;
}

bool loadFontFromFile(sf::Font& font, const std::string& path) {
    return font.openFromFile(path);
}

sf::Text makeText(const sf::Font& font, const std::string& utf8, unsigned int size) {
    return sf::Text(font, sf::String::fromUtf8(utf8.begin(), utf8.end()), size);
}

float textWidth(const sf::Text& text) {
    return text.getLocalBounds().size.x;
}

#else

bool pollUiEvent(sf::RenderWindow& window, UiEvent& out) {
    sf::Event event;
    while (window.pollEvent(event)) {
        out = UiEvent();
        switch (event.type) {
            case sf::Event::Closed:
                out.type = UiEvent::Closed;
                return true;
            case sf::Event::KeyPressed:
                out.type = UiEvent::KeyPressed;
                out.key = event.key.code;
                return true;
            case sf::Event::MouseButtonPressed:
                out.type = UiEvent::MousePressed;
                out.button = event.mouseButton.button;
                out.x = event.mouseButton.x;
                out.y = event.mouseButton.y;
                return true;
            case sf::Event::MouseButtonReleased:
                out.type = UiEvent::MouseReleased;
                out.button = event.mouseButton.button;
                out.x = event.mouseButton.x;
                out.y = event.mouseButton.y;
                return true;
            case sf::Event::MouseMoved:
                out.type = UiEvent::MouseMoved;
                out.x = event.mouseMove.x;
                out.y = event.mouseMove.y;
                return true;
            case sf::Event::MouseWheelScrolled:
                out.type = UiEvent::WheelScrolled;
                out.delta = event.mouseWheelScroll.delta;
                return true;
            default:
                break;
        }
    }
    return false;
}

sf::VideoMode makeVideoMode(unsigned int width, unsigned int height) {
    return sf::VideoMode(width, height);
}

sf::PrimitiveType trianglesPrimitive() {
    return sf::Triangles;
}

bool loadFontFromFile(sf::Font& font, const std::string& path) {
    return font.loadFromFile(path);
}

sf::Text makeText(const sf::Font& font, const std::string& utf8, unsigned int size) {
    sf::Text text;
    text.setFont(font);
    text.setString(sf::String::fromUtf8(utf8.begin(), utf8.end()));
    text.setCharacterSize(size);
    return text;
}

float textWidth(const sf::Text& text) {
    return text.getLocalBounds().width;
}

#endif
