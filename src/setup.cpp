#include "setup.h"
#include "variables.h"
#include "hero.h"
#include "monster.h"
#include "mapgeneration.h"

int mapSize = 10;

void setup() {
    emptyMapLists();
    instantiateSetupArrays();
    pushBoundariesToWallList();
    heroInit();
    resetMonsters();
    assignKey();
}

void pushBoundariesToWallList() {
    // bottom boundary
    for (int j = 1; j <= mapSize; j++)
        wallPositionList.push_back({ j, mapSize + 1 });

    // top boundary
    for (int j = 1; j <= mapSize; j++)
        wallPositionList.push_back({ j, 0 });

    // left boundary
    for (int k = 1; k <= mapSize; k++)
        wallPositionList.push_back({ 0, k });

    // right boundary
    for (int k = 1; k <= mapSize; k++)
        wallPositionList.push_back({ mapSize + 1, k });
}

void setMapSize() {
    mapSize = 5 + monsterLevel * 5;
}