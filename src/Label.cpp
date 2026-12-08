#include "Label.h"

#include <utility>

Label::Label(float x, float y, std::string text, unsigned int size, sf::Color color, bool bold)
    : Widget(x, y, 0.0f, 0.0f), text_(std::move(text)), size_(size), color_(color), bold_(bold) {}

void Label::setText(std::string text) {
    text_ = std::move(text);
}

void Label::draw(sf::RenderTarget& target, const UiStyle& style) const {
    style.drawText(target, text_, x_, y_, size_, color_, bold_);
}
