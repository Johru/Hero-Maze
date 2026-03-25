#include "mapgeneration.h"
#include "variables.h"
#include "mapLayout.h"
#include "patrol.h"
#include <memory>
#include <vector>


std::vector<std::unique_ptr<Monster>> monsterList;
std::vector<Monster*> mobList;
std::vector<Witch*> witchList;
std::vector<Door*> doorList;
std::vector<Chest*> chestList;
std::vector<Chest*> greenChestList;
std::vector<Chest*> redChestList;
std::vector<std::vector<int>> wallPositionList;

std::vector<int> greenPotionsTotal = { 1, 1, 3 };
std::vector<int> redPotionsTotal = { 0, 0, 1 };

void emptyMapLists() {
    mobList.clear();
    witchList.clear();
    doorList.clear();
    chestList.clear();
    greenChestList.clear();
    redChestList.clear();
    wallPositionList.clear();
    //clear owner last!
    monsterList.clear();
}


template<typename T, typename ListType>
void registerInList(T* raw, ListType* list) {
    if (list) {
        list->push_back(raw);
    }
}


template<typename T, typename... Lists>
void spawn(
    const std::vector<std::pair<int, int>>& coords,
    const std::vector<std::vector<std::pair<int, int>>>& patrols,
    Lists*... lists)
{
    for (int i = 0; i < static_cast<int>(coords.size()); i++) {
        auto [x, y] = coords[i];

        auto specimen = std::make_unique<T>();
        specimen->pickASpot(x, y);

        if (!patrols.empty() && i < static_cast<int>(patrols.size())) {
            for (auto& [px, py] : patrols[i]) {
                specimen->patrolPath.push_back({ px, py });
            }
        }
        else {
            specimen->patrolPath.push_back({ x, y });
        }

        specimen->patrolIndex = 0;

        T* raw = specimen.get();

        monsterList.push_back(std::move(specimen));

        (registerInList(raw, lists), ...);
    }
}


void instantiateSetupArrays() {
    int currentLevel = monsterLevel - 1;
    const auto& currentMap = mapLayout[currentLevel];

    wallPositionList.clear();
    for (auto& [x, y] : currentMap.walls) {
        wallPositionList.push_back({ x, y });
    }

    spawn<Witch>(
        currentMap.witches,
        patrolPaths.witches[currentLevel],
        &witchList,
        &mobList
    );

    spawn<Skeleton>(
        currentMap.skeletons,
        patrolPaths.skeletons[currentLevel],
        &mobList
    );

    spawn<Guard>(
        currentMap.guards,
        patrolPaths.guards[currentLevel],
        &mobList
    );

    spawn<BlackDoor>(
        currentMap.blackDoor,
        {},
        &doorList
    );

    spawn<GreenDoor>(
        currentMap.greenDoors,
        {},
        &doorList
    );

    spawn<RedDoor>(
        currentMap.redDoors,
        {},
        &doorList
    );

    spawn<Monster>(
        currentMap.boss,
        patrolPaths.boss[currentLevel],
        &mobList
    );

    spawn<GreenChest>(
        currentMap.greenChests,
        {},
        &greenChestList,
        &chestList
    );

    spawn<RedChest>(
        currentMap.redChests,
        {},
        &redChestList,
        &chestList
    );
}