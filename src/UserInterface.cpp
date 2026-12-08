#include "UserInterface.h"

#include <cctype>
#include <cstdio>

namespace {

const float TOP_BAR_HEIGHT = 52.0f;
const float BOTTOM_BAR_HEIGHT = 104.0f;
const float SIDE_PANEL_WIDTH = 250.0f;
const float PADDING = 16.0f;

std::string formatDensity(double density) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%.1f %%", density * 100.0);
    return buffer;
}

}

std::string UserInterface::displayName(const std::string& id) {
    if (id == "canon") {
        return "Canon";
    }
    if (id.empty()) {
        return id;
    }
    std::string name = id;
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    return name;
}

UserInterface::UserInterface(float width, float height, const std::vector<std::string>& patternNames,
                             UiActions actions, int speed, int density, int rows, int cols)
    : width_(width),
      height_(height),
      playButton_(nullptr),
      view2d_(nullptr),
      view3d_(nullptr),
      gridButton_(nullptr),
      torusButton_(nullptr),
      cellToolButton_(nullptr),
      rowsSlider_(nullptr),
      colsSlider_(nullptr),
      generationLabel_(nullptr),
      populationLabel_(nullptr),
      densityLabel_(nullptr) {
    const float panelInner = SIDE_PANEL_WIDTH - 2.0f * PADDING;
    const float half = (panelInner - 8.0f) / 2.0f;
    const float bottomY = height_ - BOTTOM_BAR_HEIGHT;

    view2d_ = add<Button>(width_ - 196.0f, 11.0f, 88.0f, 30.0f, "2D", [actions]() { actions.setView(0); });
    view3d_ = add<Button>(width_ - 100.0f, 11.0f, 88.0f, 30.0f, "2.5D", [actions]() { actions.setView(1); });

    add<Label>(PADDING, 66.0f, "GRILLE", 12, UiStyle::ACCENT, true);
    rowsSlider_ = add<Slider>(PADDING, 86.0f, panelInner, 40.0f, "Lignes", 5, 100, rows, "", actions.setRows);
    colsSlider_ = add<Slider>(PADDING, 128.0f, panelInner, 40.0f, "Colonnes", 5, 100, cols, "", actions.setCols);
    add<Button>(PADDING, 174.0f, panelInner, 28.0f, "Appliquer (nouvelle grille)", actions.applySize);

    add<Label>(PADDING, 220.0f, "POPULATION", 12, UiStyle::ACCENT, true);
    add<Slider>(PADDING, 240.0f, panelInner, 40.0f, "Densité aléatoire", 0, 100, density, " %", actions.setDensity);
    add<Button>(PADDING, 286.0f, half, 28.0f, "Aléatoire", actions.randomize);
    add<Button>(PADDING + half + 8.0f, 286.0f, half, 28.0f, "Vider", actions.clear);

    add<Label>(PADDING, 332.0f, "MOTIFS", 12, UiStyle::ACCENT, true);
    for (std::size_t i = 0; i < patternNames.size(); ++i) {
        const std::string id = patternNames[i];
        const float bx = PADDING + static_cast<float>(i % 2) * (half + 8.0f);
        const float by = 354.0f + static_cast<float>(i / 2) * 32.0f;
        Button* button = add<Button>(bx, by, half, 26.0f, displayName(id), [actions, id]() { actions.selectPattern(id); });
        patternButtons_.emplace_back(id, button);
    }
    cellToolButton_ = add<Button>(PADDING, 354.0f + 4.0f * 32.0f + 2.0f, panelInner, 28.0f, "Outil : cellule", actions.cellTool);

    add<Label>(PADDING, 536.0f, "OPTIONS", 12, UiStyle::ACCENT, true);
    gridButton_ = add<Button>(PADDING, 558.0f, panelInner, 26.0f, "Lignes de la grille", actions.toggleGridLines);
    torusButton_ = add<Button>(PADDING, 590.0f, panelInner, 26.0f, "Grille torique", actions.toggleTorus);
    add<Button>(PADDING, 626.0f, half, 28.0f, "Sauver", actions.save);
    add<Button>(PADDING + half + 8.0f, 626.0f, half, 28.0f, "Charger", actions.load);

    playButton_ = add<Button>(SIDE_PANEL_WIDTH + 20.0f, bottomY + 14.0f, 120.0f, 36.0f, "Pause", actions.togglePlay);
    add<Button>(SIDE_PANEL_WIDTH + 148.0f, bottomY + 14.0f, 90.0f, 36.0f, "Pas", actions.step);
    add<Button>(SIDE_PANEL_WIDTH + 246.0f, bottomY + 14.0f, 124.0f, 36.0f, "Réinitialiser", actions.reset);
    add<Slider>(SIDE_PANEL_WIDTH + 400.0f, bottomY + 10.0f, 230.0f, 40.0f, "Vitesse", 1, 30, speed, " gen/s", actions.setSpeed);

    const float statsX = SIDE_PANEL_WIDTH + 650.0f;
    add<Label>(statsX, bottomY + 10.0f, "GÉNÉRATION", 10, UiStyle::TEXT_DIM, true);
    generationLabel_ = add<Label>(statsX, bottomY + 24.0f, "0", 20, UiStyle::TEXT, true);
    add<Label>(statsX + 100.0f, bottomY + 10.0f, "POPULATION", 10, UiStyle::TEXT_DIM, true);
    populationLabel_ = add<Label>(statsX + 100.0f, bottomY + 24.0f, "0", 20, UiStyle::TEXT, true);
    add<Label>(statsX + 200.0f, bottomY + 10.0f, "DENSITÉ", 10, UiStyle::TEXT_DIM, true);
    densityLabel_ = add<Label>(statsX + 200.0f, bottomY + 24.0f, "0.0 %", 20, UiStyle::TEXT, true);

    add<Label>(SIDE_PANEL_WIDTH + 20.0f, bottomY + 62.0f,
               "Clic G : activer   Clic D : effacer   Glisser : dessiner   Espace : lecture/pause   N : pas   Retour : réinit.",
               11, UiStyle::TEXT_DIM, false);
    add<Label>(SIDE_PANEL_WIDTH + 20.0f, bottomY + 80.0f,
               "Motifs au curseur : B C P U L R G   V : vue   X : grille   2.5D : molette, flèches, clic milieu",
               11, UiStyle::TEXT_DIM, false);
}

Viewport UserInterface::gridArea() const {
    return {SIDE_PANEL_WIDTH, TOP_BAR_HEIGHT, width_ - SIDE_PANEL_WIDTH, height_ - TOP_BAR_HEIGHT - BOTTOM_BAR_HEIGHT};
}

bool UserInterface::handleEvent(const UiEvent& event) {
    bool consumed = false;
    for (auto& widget : widgets_) {
        if (widget->handleEvent(event)) {
            consumed = true;
            if (event.type != UiEvent::MouseMoved) {
                break;
            }
        }
    }
    return consumed;
}

void UserInterface::setRows(int rows) {
    rowsSlider_->setValue(rows);
}

void UserInterface::setCols(int cols) {
    colsSlider_->setValue(cols);
}

void UserInterface::update(const UiStatus& status) {
    status_ = status;
    playButton_->setLabel(status.running ? "Pause" : "Lecture");
    playButton_->setActive(!status.running);
    view2d_->setActive(!status.view3d);
    view3d_->setActive(status.view3d);
    gridButton_->setActive(status.gridLines);
    torusButton_->setActive(status.torus);
    cellToolButton_->setActive(!status.patternTool);
    for (auto& entry : patternButtons_) {
        entry.second->setActive(status.patternTool && entry.first == status.pattern);
    }
    generationLabel_->setText(std::to_string(status.generation));
    populationLabel_->setText(std::to_string(status.population));
    densityLabel_->setText(formatDensity(status.density));
}

void UserInterface::drawPanels(sf::RenderTarget& target) const {
    style_.fillRect(target, 0.0f, 0.0f, width_, TOP_BAR_HEIGHT, UiStyle::PANEL);
    style_.fillRect(target, 0.0f, TOP_BAR_HEIGHT - 2.0f, width_, 2.0f, UiStyle::ACCENT_DARK);
    style_.fillRect(target, 0.0f, TOP_BAR_HEIGHT, SIDE_PANEL_WIDTH, height_ - TOP_BAR_HEIGHT, UiStyle::PANEL);
    style_.fillRect(target, SIDE_PANEL_WIDTH - 1.0f, TOP_BAR_HEIGHT, 1.0f, height_ - TOP_BAR_HEIGHT, UiStyle::PANEL_BORDER);
    style_.fillRect(target, SIDE_PANEL_WIDTH, height_ - BOTTOM_BAR_HEIGHT, width_ - SIDE_PANEL_WIDTH, BOTTOM_BAR_HEIGHT, UiStyle::PANEL);
    style_.fillRect(target, SIDE_PANEL_WIDTH, height_ - BOTTOM_BAR_HEIGHT, width_ - SIDE_PANEL_WIDTH, 1.0f, UiStyle::PANEL_BORDER);
}

void UserInterface::drawStatusChip(sf::RenderTarget& target) const {
    sf::Color color = UiStyle::RUNNING;
    if (status_.state == "PAUSE") {
        color = UiStyle::PAUSED;
    } else if (status_.state == "STABLE" || status_.state == "TERMINÉ") {
        color = UiStyle::STABLE;
    }
    const float chipX = 262.0f;
    const float chipWidth = style_.textWidth(status_.state, 13, true) + 40.0f;
    style_.fillRect(target, chipX, 12.0f, chipWidth, 28.0f, UiStyle::BUTTON_FILL);
    style_.strokeRect(target, chipX, 12.0f, chipWidth, 28.0f, 1.0f, color);
    style_.fillRect(target, chipX + 8.0f, 22.0f, 8.0f, 8.0f, color);
    style_.drawText(target, status_.state, chipX + 22.0f, 17.0f, 13, color, true);
    style_.drawText(target, status_.message, chipX + chipWidth + 16.0f, 18.0f, 13, UiStyle::TEXT_DIM);
}

void UserInterface::draw(sf::RenderTarget& target) const {
    drawPanels(target);
    style_.drawText(target, "GAME OF LIFE", PADDING, 11.0f, 22, UiStyle::ACCENT_LIGHT, true);
    drawStatusChip(target);
    for (const auto& widget : widgets_) {
        widget->draw(target, style_);
    }
}
