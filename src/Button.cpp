#include "Button.h"

#include <utility>

Button::Button(float x, float y, float w, float h, std::string label, std::function<void()> onClick)
    : Widget(x, y, w, h), label_(std::move(label)), onClick_(std::move(onClick)), active_(false), hovered_(false) {}

void Button::setActive(bool active) {
    active_ = active;
}

void Button::setLabel(std::string label) {
    label_ = std::move(label);
}

bool Button::handleEvent(const UiEvent& event) {
    if (event.type == UiEvent::MouseMoved) {
        hovered_ = contains(event.x, event.y);
        return false;
    }
    if (event.type == UiEvent::MousePressed && event.button == sf::Mouse::Button::Left && contains(event.x, event.y)) {
        if (onClick_) {
            onClick_();
        }
        return true;
    }
    return false;
}

void Button::draw(sf::RenderTarget& target, const UiStyle& style) const {
    const sf::Color fill = active_ ? UiStyle::ACCENT_DARK : (hovered_ ? UiStyle::BUTTON_HOVER : UiStyle::BUTTON_FILL);
    const sf::Color border = active_ ? UiStyle::ACCENT_LIGHT : (hovered_ ? UiStyle::ACCENT : UiStyle::PANEL_BORDER);
    style.fillRect(target, x_, y_, w_, h_, fill);
    style.strokeRect(target, x_, y_, w_, h_, 1.0f, border);
    const unsigned int size = 13;
    const float width = style.textWidth(label_, size, active_);
    style.drawText(target, label_, x_ + (w_ - width) / 2.0f, y_ + (h_ - 17.0f) / 2.0f, size,
                   active_ ? UiStyle::TEXT : UiStyle::ACCENT_LIGHT, active_);
}
