#pragma once

#include <string>

#include "Runner.h"

class ConsoleRunner : public Runner {
public:
    ConsoleRunner(int maxIterations, std::string outputDir);
    void run(Game& game) override;

private:
    std::string filePath(int iteration) const;

    int maxIterations_;
    std::string outputDir_;
};
