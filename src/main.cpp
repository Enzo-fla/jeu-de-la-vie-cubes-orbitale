#include <algorithm>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <string>

#include "BoundedTopology.h"
#include "ConsoleRunner.h"
#include "ConwayRule.h"
#include "Game.h"
#include "GridReader.h"
#ifndef NO_GUI
#include "GuiRunner.h"
#endif
#include "Tests.h"
#include "ToricTopology.h"

namespace {

struct Options {
    std::string input;
    bool gui = false;
    bool view3d = false;
    bool torus = false;
    bool test = false;
    int iterations = -1;
    int delay = 100;
};

void printUsage(const char* program) {
    std::cerr << "Usage : " << program << " <fichier> [--gui] [--3d] [--torus] [--iterations N] [--delay MS]\n"
              << "        " << program << " --test\n"
              << "Sans --gui : mode console, une iteration par fichier dans <fichier>_out\n"
              << "--gui : interface graphique (--3d : demarre en vue 2.5D)\n";
}

int parseInt(const std::string& text, const std::string& option) {
    try {
        std::size_t used = 0;
        int value = std::stoi(text, &used);
        if (used != text.size()) {
            throw std::invalid_argument(option);
        }
        return value;
    } catch (const std::exception&) {
        throw std::invalid_argument("Valeur invalide pour " + option + " : " + text);
    }
}

Options parseArguments(int argc, char* argv[]) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--gui") {
            options.gui = true;
        } else if (arg == "--3d") {
            options.gui = true;
            options.view3d = true;
        } else if (arg == "--torus") {
            options.torus = true;
        } else if (arg == "--test") {
            options.test = true;
        } else if (arg == "--iterations" || arg == "--delay") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Valeur manquante pour " + arg);
            }
            int value = parseInt(argv[++i], arg);
            if (arg == "--iterations") {
                options.iterations = value;
            } else {
                options.delay = value;
            }
        } else if (!arg.empty() && arg[0] == '-') {
            throw std::invalid_argument("Option inconnue : " + arg);
        } else if (options.input.empty()) {
            options.input = arg;
        } else {
            throw std::invalid_argument("Un seul fichier d'entree est attendu");
        }
    }
    return options;
}

}

int main(int argc, char* argv[]) {
    try {
        const Options options = parseArguments(argc, argv);
        if (options.test) {
            return runAllTests() == 0 ? 0 : 1;
        }
        if (options.input.empty()) {
            printUsage(argv[0]);
            return 1;
        }

        Grid grid = GridReader().load(options.input);

        std::shared_ptr<const Topology> topology;
        if (options.torus) {
            topology = std::make_shared<const ToricTopology>();
        } else {
            topology = std::make_shared<const BoundedTopology>();
        }
        Game game(std::move(grid), std::make_shared<const ConwayRule>(), topology);

        std::unique_ptr<Runner> runner;
        if (options.gui) {
#ifdef NO_GUI
            throw std::invalid_argument("Mode graphique indisponible : programme compile sans SFML (-DNO_GUI)");
#else
            runner = std::make_unique<GuiRunner>(options.delay, std::max(options.iterations, 0), options.view3d,
                                                 options.torus, "sauvegarde.txt");
#endif
        } else {
            const std::string outputDir = std::filesystem::path(options.input).stem().string() + "_out";
            runner = std::make_unique<ConsoleRunner>(options.iterations < 0 ? 100 : options.iterations, outputDir);
        }
        runner->run(game);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
