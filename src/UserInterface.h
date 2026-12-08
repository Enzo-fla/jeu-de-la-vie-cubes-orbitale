#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Button.h"
#include "Label.h"
#include "Slider.h"
#include "UiStyle.h"
#include "Viewport.h"
#include "Widget.h"

struct UiActions {
    std::function<void()> togglePlay;
    std::function<void()> step;
    std::function<void()> reset;
    std::function<void()> clear;
    std::function<void()> randomize;
    std::function<void()> applySize;
    std::function<void()> save;
    std::function<void()> load;
    std::function<void()> toggleGridLines;
    std::function<void()> toggleTorus;
    std::function<void()> cellTool;
    std::function<void(int)> setView;
    std::function<void(int)> setSpeed;
    std::function<void(int)> setDensity;
    std::function<void(int)> setRows;
    std::function<void(int)> setCols;
    std::function<void(const std::string&)> selectPattern;
};

struct UiStatus {
    int generation = 0;
    int population = 0;
    double density = 0.0;
    std::string state;
    std::string message;
    bool running = true;
    bool view3d = false;
    bool gridLines = true;
    bool torus = false;
    bool patternTool = false;
    std::string pattern;
};

class UserInterface {
public:
    UserInterface(float width, float height, const std::vector<std::string>& patternNames, UiActions actions,
                  int speed, int density, int rows, int cols);

    Viewport gridArea() const;
    bool handleEvent(const UiEvent& event);
    void update(const UiStatus& status);
    void draw(sf::RenderTarget& target) const;

    void setRows(int rows);
    void setCols(int cols);

private:
    template <typename T, typename... Args>
    T* add(Args&&... args) {
        auto widget = std::make_unique<T>(std::forward<Args>(args)...);
        T* raw = widget.get();
        widgets_.push_back(std::move(widget));
        return raw;
    }

    static std::string displayName(const std::string& id);
    void drawPanels(sf::RenderTarget& target) const;
    void drawStatusChip(sf::RenderTarget& target) const;

    UiStyle style_;
    float width_;
    float height_;
    std::vector<std::unique_ptr<Widget>> widgets_;
    Button* playButton_;
    Button* view2d_;
    Button* view3d_;
    Button* gridButton_;
    Button* torusButton_;
    Button* cellToolButton_;
    Slider* rowsSlider_;
    Slider* colsSlider_;
    Label* generationLabel_;
    Label* populationLabel_;
    Label* densityLabel_;
    std::vector<std::pair<std::string, Button*>> patternButtons_;
    UiStatus status_;
};
