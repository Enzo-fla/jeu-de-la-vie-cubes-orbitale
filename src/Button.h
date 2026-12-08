#pragma once

#include <functional>
#include <string>

#include "Widget.h"

class Button : public Widget {
public:
    Button(float x, float y, float w, float h, std::string label, std::function<void()> onClick);

    void setActive(bool active);
    void setLabel(std::string label);
    void draw(sf::RenderTarget& target, const UiStyle& style) const override;
    bool handleEvent(const UiEvent& event) override;

private:
    std::string label_;
    std::function<void()> onClick_;
    bool active_;
    bool hovered_;
};
