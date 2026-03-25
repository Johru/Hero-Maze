#include "mapLayout.h"
#include <sstream>

ParsedLevel parseLevel(const std::string& layout) {
    ParsedLevel result;

    std::istringstream stream(layout);
    std::string row;
    int y = 0;

    while (std::getline(stream, row)) {
        if (row.empty() || row.find_first_not_of(" \t\r\n") == std::string::npos) continue;

        for (int x = 0; x < (int)row.size(); x++) {
            switch (row[x]) {
            case '#': result.walls.push_back({ x + 1, y + 1 }); break;
            case 'W': result.witches.push_back({ x + 1, y + 1 }); break;
            case 'T': result.guards.push_back({ x + 1, y + 1 }); break;
            case 'S': result.skeletons.push_back({ x + 1, y + 1 }); break;
            case 'K': result.boss.push_back({ x + 1, y + 1 }); break;
            case 'b': result.blackDoor.push_back({ x + 1, y + 1 }); break;
            case 'g': result.greenDoors.push_back({ x + 1, y + 1 }); break;
            case 'r': result.redDoors.push_back({ x + 1, y + 1 }); break;
            case 'G': result.greenChests.push_back({ x + 1, y + 1 }); break;
            case 'R': result.redChests.push_back({ x + 1, y + 1 }); break;
            default: break;
            }
        }
        y++;
    }

    return result;
}

const std::vector<ParsedLevel> mapLayout = {
    parseLevel(
        "..#.gS.##G\n"
        ".##.##.#..\n"
        ".....#g#.S\n"
        ".###.#....\n"
        ".#.#.#.###\n"
        ".#.#...#S.\n"
        ".....#....\n"
        "##.....#g#\n"
        "....####..\n"
        ".G#W...#Kb\n"
    ),
    parseLevel(
        ".#...#G#....S..\n"
        ".....#..T......\n"
        ".##..#####r###.\n"
        ".#S........#...\n"
        "...##.##...###.\n"
        "##.#.......#.T.\n"
        "W#.#.#.##.#..##\n"
        ".#...#..#.#....\n"
        ".###.#T.#.####.\n"
        ".....#R.#.#....\n"
        ".###.####..T...\n"
        "...........##..\n"
        "###.S#.##.##...\n"
        "..r..#..#..#.##\n"
        "G.#..#.....#Kgb\n"
    ),
    parseLevel(
        ".##.g...T...#.....SR\n"
        "....#.G####.#.#..#S.\n"
        "#r#.#.R#..r...#..#..\n"
        "W.#.####.###G.#..###\n"
        "GG#.S....#.####.T...\n"
        "###.###.##.#.G####S.\n"
        "....#......#.G#..#..\n"
        ".####.####.#r##..#..\n"
        ".R#...#.T..#...T....\n"
        ".##.#.#..#...###.###\n"
        ".Sr.#.#R.#.#.#G..#G.\n"
        ".##...####.#.###.##.\n"
        ".#.##.....S..T....#.\n"
        "....##.##.#####.#.#r\n"
        "g##.....#.#G.Tr.#..T\n"
        "..#.###...#####T##.#\n"
        "..#S#...#...........\n"
        "W.#G#.###.#.###..##K\n"
        "#####.#...#.TR#..#..\n"
        "RS........##..#..#.b\n"
    ),
};