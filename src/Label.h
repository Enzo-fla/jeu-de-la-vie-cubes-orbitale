#pragma once

#include <string>

#include "Widget.h"

class Label : public Widget {
public:
    Label(float x, float y, std::string text, unsigned int size, sf::Color color, bool bold);

    void setText(std::string text);
    void draw(sf::RenderTarget& target, const UiStyle& style) const override;

private:
    std::string text_;
    unsigned int size_;
    sf::Color color_;
    bool bold_;
};
