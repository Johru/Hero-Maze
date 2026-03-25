#pragma once
#include <vector>
#include <utility>

using Coord = std::pair<int, int>;
using PatrolPath = std::vector<Coord>;           
using LevelPaths = std::vector<PatrolPath>;      
using AllLevels = std::vector<LevelPaths>;      

struct PatrolPaths {
    AllLevels witches;
    AllLevels skeletons;
    AllLevels guards;
    AllLevels boss;
};

extern const PatrolPaths patrolPaths;