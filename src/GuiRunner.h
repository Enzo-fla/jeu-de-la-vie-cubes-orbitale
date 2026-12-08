#pragma once

#include <memory>
#include <string>
#include <vector>

#include "PatternLibrary.h"
#include "Renderer.h"
#include "Runner.h"

class GuiRunner : public Runner {
public:
    GuiRunner(int delayMs, int maxIterations, bool start3d, bool torus, std::string savePath);
    void run(Game& game) override;

private:
    std::vector<std::unique_ptr<Renderer>> renderers_;
    PatternLibrary patterns_;
    std::size_t current_;
    int speed_;
    int maxIterations_;
    bool torus_;
    std::string savePath_;
};
