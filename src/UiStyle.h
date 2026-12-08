#pragma once

#include <string>

#include "SfmlCompat.h"

class UiStyle {
public:
    UiStyle();

    bool hasFont() const;
    void drawText(sf::RenderTarget& target, const std::string& text, float x, float y, unsigned int size,
                  const sf::Color& color, bool bold = false) const;
    float textWidth(const std::string& text, unsigned int size, bool bold = false) const;
    void fillRect(sf::RenderTarget& target, float x, float y, float w, float h, const sf::Color& color) const;
    void strokeRect(sf::RenderTarget& target, float x, float y, float w, float h, float thickness,
                    const sf::Color& color) const;

    static inline const sf::Color BACKGROUND{8, 7, 14};
    static inline const sf::Color PANEL{14, 12, 25};
    static inline const sf::Color PANEL_BORDER{62, 42, 112};
    static inline const sf::Color ACCENT{139, 92, 246};
    static inline const sf::Color ACCENT_LIGHT{196, 181, 253};
    static inline const sf::Color ACCENT_DARK{91, 58, 180};
    static inline const sf::Color TEXT{226, 224, 240};
    static inline const sf::Color TEXT_DIM{140, 138, 168};
    static inline const sf::Color BUTTON_FILL{30, 25, 50};
    static inline const sf::Color BUTTON_HOVER{48, 38, 80};
    static inline const sf::Color TRACK{40, 34, 66};
    static inline const sf::Color RUNNING{110, 231, 183};
    static inline const sf::Color PAUSED{251, 191, 36};
    static inline const sf::Color STABLE{125, 211, 252};

private:
    const sf::Font& fontFor(bool bold) const;

    sf::Font regular_;
    sf::Font bold_;
    bool regularLoaded_;
    bool boldLoaded_;
};
