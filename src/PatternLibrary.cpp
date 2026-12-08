#include "PatternLibrary.h"

#include <stdexcept>
#include <utility>

PatternLibrary::PatternLibrary() {
    add("bloc", {"##", "##"});
    add("clignotant", {"###"});
    add("planeur", {".#.", "..#", "###"});
    add("pulsar", {
        "..###...###..",
        ".............",
        "#....#.#....#",
        "#....#.#....#",
        "#....#.#....#",
        "..###...###..",
        ".............",
        "..###...###..",
        "#....#.#....#",
        "#....#.#....#",
        "#....#.#....#",
        ".............",
        "..###...###.."
    });
    add("vaisseau", {".#..#", "#....", "#...#", "####."});
    add("pentomino", {".##", "##.", ".#."});
    add("canon", {
        "........................#...........",
        "......................#.#...........",
        "............##......##............##",
        "...........#...#....##............##",
        "##........#.....#...##..............",
        "##........#...#.##....#.#...........",
        "..........#.....#.......#...........",
        "...........#...#....................",
        "............##......................"
    });
}

const Pattern& PatternLibrary::get(const std::string& name) const {
    auto it = patterns_.find(name);
    if (it == patterns_.end()) {
        throw std::invalid_argument("Motif inconnu : " + name);
    }
    return it->second;
}

const std::vector<std::string>& PatternLibrary::names() const {
    return order_;
}

void PatternLibrary::add(const std::string& name, std::vector<std::string> rows) {
    patterns_.emplace(name, Pattern(name, std::move(rows)));
    order_.push_back(name);
}
