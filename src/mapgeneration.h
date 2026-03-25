#pragma once
#include <vector>
#include <memory>
#include "classes.h"

extern std::vector<std::unique_ptr<Monster>> monsterList;
extern std::vector<Monster*> mobList;
extern std::vector<Witch*> witchList;
extern std::vector<Door*> doorList;
extern std::vector<Chest*> chestList;
extern std::vector<Chest*> greenChestList;
extern std::vector<Chest*> redChestList;
extern std::vector<std::vector<int>> wallPositionList;
extern std::vector<int> greenPotionsTotal;
extern std::vector<int> redPotionsTotal;

void emptyMapLists();
void instantiateSetupArrays();