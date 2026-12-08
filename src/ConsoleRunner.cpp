#include "ConsoleRunner.h"

#include <filesystem>
#include <iostream>
#include <utility>

#include "GridWriter.h"

ConsoleRunner::ConsoleRunner(int maxIterations, std::string outputDir)
    : maxIterations_(maxIterations), outputDir_(std::move(outputDir)) {}

void ConsoleRunner::run(Game& game) {
    std::filesystem::create_directories(outputDir_);
    GridWriter writer;
    writer.write(game.getGrid(), filePath(0));
    int written = 0;
    for (int i = 1; i <= maxIterations_; ++i) {
        game.step();
        if (!game.hasEvolved()) {
            std::cout << "L'automate n'evolue plus a l'iteration " << i << ".\n";
            break;
        }
        writer.write(game.getGrid(), filePath(i));
        written = i;
    }
    std::cout << written + 1 << " fichier(s) ecrit(s) dans " << outputDir_ << "\n";
}

std::string ConsoleRunner::filePath(int iteration) const {
    return (std::filesystem::path(outputDir_) / ("iteration_" + std::to_string(iteration) + ".txt")).string();
}
