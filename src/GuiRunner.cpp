#include "GuiRunner.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <utility>

#include "BoundedTopology.h"
#include "Grid3DRenderer.h"
#include "GridReader.h"
#include "GridRenderer.h"
#include "GridWriter.h"
#include "ToricTopology.h"
#include "UserInterface.h"

namespace {

const unsigned int WINDOW_WIDTH = 1200;
const unsigned int WINDOW_HEIGHT = 780;
const int MIN_SPEED = 1;
const int MAX_SPEED = 30;
const int MAX_STEPS_PER_FRAME = 5;
const int DEFAULT_DENSITY = 25;
const int MESSAGE_DURATION_MS = 2500;

enum class Tool { Cell, Pattern };

class Session {
public:
    Session(Game& game, std::vector<std::unique_ptr<Renderer>>& renderers, const PatternLibrary& patterns,
            std::size_t current, int speed, int maxIterations, bool torus, std::string savePath)
        : game_(game),
          renderers_(renderers),
          patterns_(patterns),
          current_(current),
          speed_(speed),
          density_(DEFAULT_DENSITY),
          rowsSelected_(game.getGrid().getRows()),
          colsSelected_(game.getGrid().getCols()),
          maxIterations_(maxIterations),
          torus_(torus),
          savePath_(std::move(savePath)),
          initial_(game.getGrid()) {}

    void run();

private:
    UiActions makeActions();
    UiStatus makeStatus() const;
    std::string stateLabel() const;
    bool pickAtMouse(int x, int y, int& row, int& col) const;
    void handleGridEvent(const UiEvent& event);
    void handleKey(sf::Keyboard::Key key);
    void placeAtCursor(const std::string& name);
    void paintTo(int row, int col);
    void say(const std::string& text);
    void advance(double seconds);
    bool limitReached() const;

    Game& game_;
    std::vector<std::unique_ptr<Renderer>>& renderers_;
    const PatternLibrary& patterns_;
    std::size_t current_;
    int speed_;
    int density_;
    int rowsSelected_;
    int colsSelected_;
    int maxIterations_;
    bool torus_;
    std::string savePath_;
    Grid initial_;

    std::unique_ptr<UserInterface> ui_;
    bool running_ = true;
    bool showGridLines_ = true;
    Tool tool_ = Tool::Cell;
    std::string selectedPattern_ = "planeur";
    bool painting_ = false;
    bool paintAlive_ = true;
    int lastRow_ = -1;
    int lastCol_ = -1;
    int mouseX_ = 0;
    int mouseY_ = 0;
    double accumulator_ = 0.0;
    std::string message_;
    std::chrono::steady_clock::time_point messageUntil_ = std::chrono::steady_clock::now();
};

void Session::say(const std::string& text) {
    message_ = text;
    messageUntil_ = std::chrono::steady_clock::now() + std::chrono::milliseconds(MESSAGE_DURATION_MS);
}

bool Session::limitReached() const {
    return maxIterations_ > 0 && game_.getIteration() >= maxIterations_;
}

std::string Session::stateLabel() const {
    if (!running_) {
        return "PAUSE";
    }
    if (limitReached()) {
        return "TERMINÉ";
    }
    if (!game_.hasEvolved()) {
        return "STABLE";
    }
    return "EN COURS";
}

UiStatus Session::makeStatus() const {
    UiStatus status;
    status.generation = game_.getIteration();
    status.population = game_.getPopulation();
    status.density = game_.getDensity();
    status.state = stateLabel();
    status.message = std::chrono::steady_clock::now() < messageUntil_ ? message_ : "";
    status.running = running_;
    status.view3d = current_ == 1;
    status.gridLines = showGridLines_;
    status.torus = torus_;
    status.patternTool = tool_ == Tool::Pattern;
    status.pattern = selectedPattern_;
    return status;
}

UiActions Session::makeActions() {
    UiActions actions;
    actions.togglePlay = [this]() { running_ = !running_; };
    actions.step = [this]() {
        running_ = false;
        game_.step();
    };
    actions.reset = [this]() {
        game_.reset(initial_);
        running_ = false;
        say("Grille réinitialisée");
    };
    actions.clear = [this]() {
        game_.clear();
        say("Grille vidée");
    };
    actions.randomize = [this]() {
        game_.randomize(static_cast<double>(density_) / 100.0);
        say("Population aléatoire");
    };
    actions.applySize = [this]() {
        initial_ = Grid(rowsSelected_, colsSelected_);
        game_.reset(initial_);
        running_ = false;
        say("Nouvelle grille " + std::to_string(rowsSelected_) + " x " + std::to_string(colsSelected_));
    };
    actions.save = [this]() {
        try {
            GridWriter().write(game_.getGrid(), savePath_);
            say("Sauvegardé : " + savePath_);
        } catch (const std::exception& e) {
            say(e.what());
        }
    };
    actions.load = [this]() {
        try {
            Grid loaded = GridReader().load(savePath_);
            rowsSelected_ = loaded.getRows();
            colsSelected_ = loaded.getCols();
            ui_->setRows(rowsSelected_);
            ui_->setCols(colsSelected_);
            initial_ = loaded;
            game_.reset(std::move(loaded));
            running_ = false;
            say("Chargé : " + savePath_);
        } catch (const std::exception&) {
            say("Aucune sauvegarde lisible");
        }
    };
    actions.toggleGridLines = [this]() { showGridLines_ = !showGridLines_; };
    actions.toggleTorus = [this]() {
        torus_ = !torus_;
        if (torus_) {
            game_.setTopology(std::make_shared<const ToricTopology>());
        } else {
            game_.setTopology(std::make_shared<const BoundedTopology>());
        }
        say(torus_ ? "Topologie torique" : "Topologie à bords");
    };
    actions.cellTool = [this]() { tool_ = Tool::Cell; };
    actions.setView = [this](int view) { current_ = static_cast<std::size_t>(view) % renderers_.size(); };
    actions.setSpeed = [this](int value) { speed_ = value; };
    actions.setDensity = [this](int value) { density_ = value; };
    actions.setRows = [this](int value) { rowsSelected_ = value; };
    actions.setCols = [this](int value) { colsSelected_ = value; };
    actions.selectPattern = [this](const std::string& name) {
        selectedPattern_ = name;
        tool_ = Tool::Pattern;
    };
    return actions;
}

bool Session::pickAtMouse(int x, int y, int& row, int& col) const {
    const Viewport area = ui_->gridArea();
    return area.contains(static_cast<float>(x), static_cast<float>(y)) &&
           renderers_[current_]->pickCell(area, game_.getGrid(), x, y, row, col);
}

void Session::placeAtCursor(const std::string& name) {
    const Pattern& pattern = patterns_.get(name);
    int row = game_.getGrid().getRows() / 2;
    int col = game_.getGrid().getCols() / 2;
    pickAtMouse(mouseX_, mouseY_, row, col);
    game_.place(pattern, row - pattern.getRows() / 2, col - pattern.getCols() / 2);
}

void Session::paintTo(int row, int col) {
    if (lastRow_ < 0) {
        game_.setCellAlive(row, col, paintAlive_);
    } else {
        const int dr = row - lastRow_;
        const int dc = col - lastCol_;
        const int steps = std::max(std::abs(dr), std::abs(dc));
        if (steps == 0) {
            game_.setCellAlive(row, col, paintAlive_);
        }
        for (int i = 1; i <= steps; ++i) {
            const int r = static_cast<int>(std::lround(lastRow_ + static_cast<double>(dr) * i / steps));
            const int c = static_cast<int>(std::lround(lastCol_ + static_cast<double>(dc) * i / steps));
            game_.setCellAlive(r, c, paintAlive_);
        }
    }
    lastRow_ = row;
    lastCol_ = col;
}

void Session::handleGridEvent(const UiEvent& event) {
    int row = 0;
    int col = 0;
    if (event.type == UiEvent::MousePressed) {
        const bool left = event.button == sf::Mouse::Button::Left;
        const bool right = event.button == sf::Mouse::Button::Right;
        if ((left || right) && pickAtMouse(event.x, event.y, row, col)) {
            if (left && tool_ == Tool::Pattern) {
                const Pattern& pattern = patterns_.get(selectedPattern_);
                game_.place(pattern, row - pattern.getRows() / 2, col - pattern.getCols() / 2);
            } else {
                painting_ = true;
                paintAlive_ = left;
                lastRow_ = -1;
                paintTo(row, col);
            }
        }
    } else if (event.type == UiEvent::MouseMoved) {
        if (painting_ && pickAtMouse(event.x, event.y, row, col)) {
            paintTo(row, col);
        }
    }
}

void Session::handleKey(sf::Keyboard::Key key) {
    using Key = sf::Keyboard::Key;
    switch (key) {
        case Key::Space: running_ = !running_; break;
        case Key::N:
            running_ = false;
            game_.step();
            break;
        case Key::V: current_ = (current_ + 1) % renderers_.size(); break;
        case Key::X: showGridLines_ = !showGridLines_; break;
        case Key::Backspace:
            game_.reset(initial_);
            running_ = false;
            break;
        case Key::E: game_.clear(); break;
        case Key::H: game_.randomize(static_cast<double>(density_) / 100.0); break;
        case Key::Escape: tool_ = Tool::Cell; break;
        case Key::B: placeAtCursor("bloc"); break;
        case Key::C: placeAtCursor("clignotant"); break;
        case Key::P: placeAtCursor("planeur"); break;
        case Key::U: placeAtCursor("pulsar"); break;
        case Key::L: placeAtCursor("vaisseau"); break;
        case Key::R: placeAtCursor("pentomino"); break;
        case Key::G: placeAtCursor("canon"); break;
        default: break;
    }
}

void Session::advance(double seconds) {
    if (!running_ || !game_.hasEvolved() || limitReached()) {
        accumulator_ = 0.0;
        return;
    }
    accumulator_ += seconds;
    const double interval = 1.0 / static_cast<double>(speed_);
    int steps = 0;
    while (accumulator_ >= interval && steps < MAX_STEPS_PER_FRAME && !limitReached()) {
        game_.step();
        accumulator_ -= interval;
        ++steps;
    }
    if (steps == MAX_STEPS_PER_FRAME) {
        accumulator_ = 0.0;
    }
}

void Session::run() {
    sf::RenderWindow window(makeVideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Game of Life",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    ui_ = std::make_unique<UserInterface>(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT),
                                          patterns_.names(), makeActions(), speed_, density_, rowsSelected_,
                                          colsSelected_);

    auto last = std::chrono::steady_clock::now();
    while (window.isOpen()) {
        UiEvent event;
        while (pollUiEvent(window, event)) {
            if (event.type == UiEvent::Closed) {
                window.close();
                continue;
            }
            if (event.type == UiEvent::MouseMoved) {
                mouseX_ = event.x;
                mouseY_ = event.y;
            }
            if (event.type == UiEvent::MouseReleased) {
                painting_ = false;
                lastRow_ = -1;
            }
            const bool consumed = ui_->handleEvent(event);
            if (event.type == UiEvent::KeyPressed) {
                handleKey(event.key);
            } else if (!consumed) {
                handleGridEvent(event);
            }
            const bool wheelOutside = event.type == UiEvent::WheelScrolled &&
                                      !ui_->gridArea().contains(static_cast<float>(mouseX_), static_cast<float>(mouseY_));
            if ((!consumed || event.type == UiEvent::MouseReleased) && !wheelOutside) {
                renderers_[current_]->handleEvent(event);
            }
        }

        const auto now = std::chrono::steady_clock::now();
        advance(std::chrono::duration<double>(now - last).count());
        last = now;

        RenderOptions options;
        options.gridLines = showGridLines_;
        window.clear(UiStyle::BACKGROUND);
        renderers_[current_]->draw(window, game_.getGrid(), ui_->gridArea(), options);
        ui_->update(makeStatus());
        ui_->draw(window);
        window.display();
    }
}

}

GuiRunner::GuiRunner(int delayMs, int maxIterations, bool start3d, bool torus, std::string savePath)
    : current_(start3d ? 1 : 0),
      speed_(std::clamp(1000 / std::max(delayMs, 1), MIN_SPEED, MAX_SPEED)),
      maxIterations_(maxIterations),
      torus_(torus),
      savePath_(std::move(savePath)) {
    renderers_.push_back(std::make_unique<GridRenderer>());
    renderers_.push_back(std::make_unique<Grid3DRenderer>());
}

void GuiRunner::run(Game& game) {
    Session(game, renderers_, patterns_, current_, speed_, maxIterations_, torus_, savePath_).run();
}
