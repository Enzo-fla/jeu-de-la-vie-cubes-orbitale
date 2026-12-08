#pragma once

#include <functional>
#include <string>

#include "Widget.h"

class Slider : public Widget {
public:
    Slider(float x, float y, float w, float h, std::string label, int minValue, int maxValue, int value,
           std::string suffix, std::function<void(int)> onChange);

    int getValue() const;
    void setValue(int value);
    void draw(sf::RenderTarget& target, const UiStyle& style) const override;
    bool handleEvent(const UiEvent& event) override;

private:
    void updateFromMouse(int x);

    std::string label_;
    std::string suffix_;
    int minValue_;
    int maxValue_;
    int value_;
    bool dragging_;
    std::function<void(int)> onChange_;
};
