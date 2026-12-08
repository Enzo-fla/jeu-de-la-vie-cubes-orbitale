#include "Tests.h"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "BoundedTopology.h"
#include "ConwayRule.h"
#include "Game.h"
#include "GameTester.h"
#include "PatternLibrary.h"
#include "GridReader.h"
#include "ToricTopology.h"

namespace {

int failures = 0;

Grid make(const std::string& text) {
    std::istringstream in(text);
    return GridReader().parse(in);
}

void check(const std::string& name, bool ok) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << "\n";
    if (!ok) {
        ++failures;
    }
}

bool throwsOnParse(const std::string& text) {
    try {
        make(text);
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

}

int runAllTests() {
    failures = 0;
    GameTester tester;
    const auto bounded = std::make_shared<const BoundedTopology>();
    const auto toric = std::make_shared<const ToricTopology>();

    const Grid blinkerH = make("5 5\n0 0 0 0 0\n0 0 0 0 0\n0 1 1 1 0\n0 0 0 0 0\n0 0 0 0 0\n");
    const Grid blinkerV = make("5 5\n0 0 0 0 0\n0 0 1 0 0\n0 0 1 0 0\n0 0 1 0 0\n0 0 0 0 0\n");
    check("clignotant : 1 iteration", tester.checkGrid(blinkerH, blinkerV, 1));
    check("clignotant : 2 iterations", tester.checkGrid(blinkerH, blinkerH, 2));
    check("clignotant : 1 iteration ne redonne pas l'etat initial", !tester.checkGrid(blinkerH, blinkerH, 1));

    const Grid block = make("4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n");
    check("bloc : stable apres 10 iterations", tester.checkGrid(block, block, 10));

    const Grid empty = make("3 3\n0 0 0\n0 0 0\n0 0 0\n");
    check("grille vide : reste vide", tester.checkGrid(empty, empty, 5));

    const Grid lonely = make("3 3\n0 0 0\n0 1 0\n0 0 0\n");
    check("cellule isolee : meurt", tester.checkGrid(lonely, empty, 1));

    const Grid glider = make("6 6\n0 1 0 0 0 0\n0 0 1 0 0 0\n1 1 1 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n");
    const Grid gliderMoved = make("6 6\n0 0 0 0 0 0\n0 0 1 0 0 0\n0 0 0 1 0 0\n0 1 1 1 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n");
    check("planeur : 4 iterations (bords)", tester.checkGrid(glider, gliderMoved, 4, bounded));
    check("planeur : 4 iterations (torique)", tester.checkGrid(glider, gliderMoved, 4, toric));

    const Grid wrapStart = make("5 5\n1 1 0 0 1\n0 0 0 0 0\n0 0 0 0 0\n0 0 0 0 0\n0 0 0 0 0\n");
    const Grid wrapExpected = make("5 5\n1 0 0 0 0\n1 0 0 0 0\n0 0 0 0 0\n0 0 0 0 0\n1 0 0 0 0\n");
    check("grille torique : clignotant a cheval sur le bord", tester.checkGrid(wrapStart, wrapExpected, 1, toric));
    check("grille a bords : meme clignotant different", !tester.checkGrid(wrapStart, wrapExpected, 1, bounded));

    const Grid obstacleStart = make("3 3\n1 1 0\n1 3 0\n0 0 0\n");
    check("obstacle mort : ne devient jamais vivant", tester.checkGrid(obstacleStart, obstacleStart, 3));

    const Grid obstacleAlive = make("3 3\n0 0 0\n0 2 0\n0 0 0\n");
    check("obstacle vivant : ne meurt jamais", tester.checkGrid(obstacleAlive, obstacleAlive, 3));

    check("egalite de grilles", make("2 2\n0 1\n1 0\n") == make("2 2\n0 1\n1 0\n"));
    check("difference de grilles", make("2 2\n0 1\n1 0\n") != make("2 2\n1 1\n1 0\n"));
    check("dimensions differentes", make("1 2\n0 1\n") != make("2 1\n0\n1\n"));

    check("fichier : dimensions nulles refusees", throwsOnParse("0 5\n"));
    check("fichier : valeur manquante refusee", throwsOnParse("2 2\n0 1\n1\n"));
    check("fichier : caractere invalide refuse", throwsOnParse("2 2\n0 1\n1 x\n"));
    check("fichier : vide refuse", throwsOnParse(""));

    const PatternLibrary library;
    Game gun(Grid(40, 80), std::make_shared<const ConwayRule>(), bounded);
    gun.place(library.get("canon"), 5, 5);
    check("canon de Gosper : 36 cellules au depart", gun.getPopulation() == 36);
    for (int i = 0; i < 30; ++i) {
        gun.step();
    }
    check("canon de Gosper : un planeur emis apres 30 iterations", gun.getPopulation() == 41);

    Game edit(make("3 3\n0 0 0\n0 3 0\n0 0 2\n"), std::make_shared<const ConwayRule>(), bounded);
    edit.setCellAlive(0, 0, true);
    check("edition : cellule rendue vivante", edit.getGrid().getCell(0, 0).isAlive());
    edit.setCellAlive(1, 1, true);
    check("edition : obstacle non modifiable", edit.getGrid().getCell(1, 1).isObstacle() && !edit.getGrid().getCell(1, 1).isAlive());
    edit.setCellAlive(10, 10, true);
    edit.place(library.get("bloc"), 2, 2);
    check("edition : motif rogne aux bords de la grille", edit.getPopulation() == 2);
    edit.clear();
    check("edition : effacement conserve les obstacles", edit.getGrid().getCell(2, 2).isObstacle() && edit.getGrid().getCell(2, 2).isAlive());
    edit.randomize(1.0);
    check("edition : remplissage total sauf obstacles", edit.getPopulation() == 8);

    Game pulsar(Grid(17, 17), std::make_shared<const ConwayRule>(), bounded);
    pulsar.place(library.get("pulsar"), 2, 2);
    const int pulsarPopulation = pulsar.getPopulation();
    pulsar.step();
    check("pulsar : evolue apres 1 iteration", pulsar.hasEvolved());
    pulsar.step();
    pulsar.step();
    Game pulsarRef(Grid(17, 17), std::make_shared<const ConwayRule>(), bounded);
    pulsarRef.place(library.get("pulsar"), 2, 2);
    check("pulsar : periode 3", pulsar.getGrid() == pulsarRef.getGrid() && pulsar.getPopulation() == pulsarPopulation);

    Game reset(make("3 3\n0 1 0\n0 1 0\n0 1 0\n"), std::make_shared<const ConwayRule>(), bounded);
    reset.step();
    check("jeu : densite", reset.getDensity() > 0.32 && reset.getDensity() < 0.34);
    reset.reset(Grid(4, 6));
    check("jeu : reinitialisation (iteration, dimensions, population)",
          reset.getIteration() == 0 && reset.getGrid().getRows() == 4 && reset.getGrid().getCols() == 6 && reset.getPopulation() == 0);

    Game toricSwitch(wrapStart, std::make_shared<const ConwayRule>(), bounded);
    toricSwitch.setTopology(toric);
    toricSwitch.step();
    check("jeu : changement de topologie en cours de partie", toricSwitch.getGrid() == wrapExpected);

    check("bibliotheque : 7 motifs dans l'ordre d'affichage",
          library.names().size() == 7 && library.names().front() == "bloc" && library.names().back() == "canon");

    bool badPattern = false;
    try {
        Pattern("x", {"#.", "#"});
    } catch (const std::invalid_argument&) {
        badPattern = true;
    }
    check("motif : lignes de longueurs differentes refusees", badPattern);

    std::cout << (failures == 0 ? "Tous les tests sont passes.\n" : "Des tests ont echoue.\n");
    return failures;
}
