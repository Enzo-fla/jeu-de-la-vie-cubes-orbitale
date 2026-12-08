#include "Slider.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
const float TRACK_OFFSET = 26.0f;
const float TRACK_HEIGHT = 6.0f;
const float HANDLE_WIDTH = 10.0f;
const float HANDLE_HEIGHT = 16.0f;
}

Slider::Slider(float x, float y, float w, float h, std::string label, int minValue, int maxValue, int value,
               std::string suffix, std::function<void(int)> onChange)
    : Widget(x, y, w, h),
      label_(std::move(label)),
      suffix_(std::move(suffix)),
      minValue_(minValue),
      maxValue_(maxValue),
      value_(std::clamp(value, minValue, maxValue)),
      dragging_(false),
      onChange_(std::move(onChange)) {}

int Slider::getValue() const {
    return value_;
}

void Slider::setValue(int value) {
    value_ = std::clamp(value, minValue_, maxValue_);
}

void Slider::updateFromMouse(int x) {
    const float ratio = std::clamp((static_cast<float>(x) - x_) / w_, 0.0f, 1.0f);
    const int value = minValue_ + static_cast<int>(std::lround(ratio * static_cast<float>(maxValue_ - minValue_)));
    if (value != value_) {
        value_ = value;
        if (onChange_) {
            onChange_(value_);
        }
    }
}

bool Slider::handleEvent(const UiEvent& event) {
    if (event.type == UiEvent::MousePressed && event.button == sf::Mouse::Button::Left && contains(event.x, event.y)) {
        dragging_ = true;
        updateFromMouse(event.x);
        return true;
    }
    if (event.type == UiEvent::MouseMoved && dragging_) {
        updateFromMouse(event.x);
        return true;
    }
    if (event.type == UiEvent::MouseReleased && dragging_) {
        dragging_ = false;
        return true;
    }
    return false;
}

void Slider::draw(sf::RenderTarget& target, const UiStyle& style) const {
    style.drawText(target, label_, x_, y_, 12, UiStyle::TEXT_DIM);
    const std::string valueText = std::to_string(value_) + suffix_;
    style.drawText(target, valueText, x_ + w_ - style.textWidth(valueText, 12, true), y_, 12, UiStyle::ACCENT_LIGHT, true);

    const float trackY = y_ + TRACK_OFFSET;
    const float ratio = static_cast<float>(value_ - minValue_) / static_cast<float>(std::max(1, maxValue_ - minValue_));
    style.fillRect(target, x_, trackY, w_, TRACK_HEIGHT, UiStyle::TRACK);
    style.fillRect(target, x_, trackY, w_ * ratio, TRACK_HEIGHT, UiStyle::ACCENT);
    const float handleX = x_ + w_ * ratio - HANDLE_WIDTH / 2.0f;
    style.fillRect(target, handleX, trackY + TRACK_HEIGHT / 2.0f - HANDLE_HEIGHT / 2.0f, HANDLE_WIDTH, HANDLE_HEIGHT,
                   UiStyle::ACCENT_LIGHT);
}
