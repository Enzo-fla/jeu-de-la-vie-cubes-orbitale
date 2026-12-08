#pragma once

#include "SfmlCompat.h"
#include "UiStyle.h"

class Widget {
public:
    Widget(float x, float y, float w, float h) : x_(x), y_(y), w_(w), h_(h) {}
    virtual ~Widget() = default;

    virtual void draw(sf::RenderTarget& target, const UiStyle& style) const = 0;
    virtual bool handleEvent(const UiEvent&) { return false; }

    bool contains(int px, int py) const {
        return static_cast<float>(px) >= x_ && static_cast<float>(px) < x_ + w_ && static_cast<float>(py) >= y_ &&
               static_cast<float>(py) < y_ + h_;
    }

protected:
    float x_;
    float y_;
    float w_;
    float h_;
};
