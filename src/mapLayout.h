#pragma once
#include <vector>
#include <string>
#include <utility>

using Coord = std::pair<int, int>;

struct ParsedLevel {
    std::vector<Coord> walls;
    std::vector<Coord> witches;
    std::vector<Coord> guards;
    std::vector<Coord> skeletons;
    std::vector<Coord> boss;
    std::vector<Coord> greenChests;
    std::vector<Coord> redChests;
    std::vector<Coord> greenDoors;
    std::vector<Coord> redDoors;
    std::vector<Coord> blackDoor;
};

ParsedLevel parseLevel(const std::string& layout);

extern const std::vector<ParsedLevel> mapLayout;