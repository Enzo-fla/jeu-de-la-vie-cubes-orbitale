#include "UiStyle.h"

#include <iostream>
#include <vector>

namespace {

bool loadFirst(sf::Font& font, const std::vector<std::string>& paths) {
    for (const std::string& path : paths) {
        if (loadFontFromFile(font, path)) {
            return true;
        }
    }
    return false;
}

}

UiStyle::UiStyle() : regularLoaded_(false), boldLoaded_(false) {
    regularLoaded_ = loadFirst(regular_, {"assets/DejaVuSans.ttf",
                                          "../assets/DejaVuSans.ttf",
                                          "C:/Windows/Fonts/segoeui.ttf",
                                          "C:/Windows/Fonts/arial.ttf",
                                          "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                                          "/Library/Fonts/Arial.ttf",
                                          "/System/Library/Fonts/Supplemental/Arial.ttf"});
    boldLoaded_ = loadFirst(bold_, {"assets/DejaVuSans-Bold.ttf",
                                    "../assets/DejaVuSans-Bold.ttf",
                                    "C:/Windows/Fonts/segoeuib.ttf",
                                    "C:/Windows/Fonts/arialbd.ttf",
                                    "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"});
    if (!regularLoaded_) {
        std::cerr << "Avertissement : aucune police trouvee (dossier assets/), le texte ne sera pas affiche.\n";
    }
}

bool UiStyle::hasFont() const {
    return regularLoaded_;
}

const sf::Font& UiStyle::fontFor(bool bold) const {
    return (bold && boldLoaded_) ? bold_ : regular_;
}

void UiStyle::drawText(sf::RenderTarget& target, const std::string& text, float x, float y, unsigned int size,
                       const sf::Color& color, bool bold) const {
    if (!regularLoaded_ || text.empty()) {
        return;
    }
    sf::Text drawable = makeText(fontFor(bold), text, size);
    drawable.setFillColor(color);
    drawable.setPosition(sf::Vector2f(x, y));
    target.draw(drawable);
}

float UiStyle::textWidth(const std::string& text, unsigned int size, bool bold) const {
    if (!regularLoaded_ || text.empty()) {
        return 0.0f;
    }
    return ::textWidth(makeText(fontFor(bold), text, size));
}

void UiStyle::fillRect(sf::RenderTarget& target, float x, float y, float w, float h, const sf::Color& color) const {
    sf::VertexArray array(trianglesPrimitive());
    appendRect(array, x, y, w, h, color);
    target.draw(array);
}

void UiStyle::strokeRect(sf::RenderTarget& target, float x, float y, float w, float h, float thickness,
                         const sf::Color& color) const {
    sf::VertexArray array(trianglesPrimitive());
    appendRect(array, x, y, w, thickness, color);
    appendRect(array, x, y + h - thickness, w, thickness, color);
    appendRect(array, x, y, thickness, h, color);
    appendRect(array, x + w - thickness, y, thickness, h, color);
    target.draw(array);
}
