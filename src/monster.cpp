#include "monster.h"
#include "hero.h"
#include "variables.h"
#include "utility.h"
#include "mapgeneration.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

extern bool escapedown;
extern int scrollingModifierX;
extern int scrollingModifierY;

std::vector<std::vector<int>> losArray;
bool unblocked = false;

void renderMonster(SDL_Renderer* renderer, Monster* specimen) {
    if (!specimen || !specimen->alive) return;
    if (specimen->x - scrollingModifierX > 10) return;
    if (specimen->y - scrollingModifierY > 10) return;

    SDL_Texture* tex = getSprite(specimen->image);
    if (!tex) return;

    SDL_Rect dst = {
        (specimen->x - 1 - scrollingModifierX) * tileWidth,
        (specimen->y - 1 - scrollingModifierY) * tileWidth,
        tileWidth,
        tileWidth
    };

    SDL_RenderCopy(renderer, tex, nullptr, &dst);
}

void renderDeadMonster(SDL_Renderer* renderer, Monster* specimen) {
    if (!specimen || specimen->alive) return;
    if (specimen->x - scrollingModifierX > 10) return;
    if (specimen->y - scrollingModifierY > 10) return;

    SDL_Texture* tex = getSprite(SpriteName::Blood);
    if (!tex) return;

    SDL_Rect dst = {
        (specimen->x - 1 - scrollingModifierX) * tileWidth,
        (specimen->y - 1 - scrollingModifierY) * tileWidth,
        tileWidth,
        tileWidth
    };

    SDL_RenderCopy(renderer, tex, nullptr, &dst);
}

void renderAllMonsters(SDL_Renderer* renderer) {
    for (Chest* chest : chestList) {
        renderMonster(renderer, chest);
    }

    for (Door* door : doorList) {
        renderMonster(renderer, door);
    }

    for (Monster* mob : mobList) {
        renderDeadMonster(renderer, mob);
    }

    for (Monster* mob : mobList) {
        renderMonster(renderer, mob);
    }
}

void resetMonsters() {
    for (auto& monster : monsterList) {
        monster->init();
    }

    Chest* greenKeyChest = nullptr;
    Chest* redKeyChest = nullptr;
    Chest* swordChest = nullptr;

    if (!greenChestList.empty()) {
        greenKeyChest = greenChestList[rand() % greenChestList.size()];
    }

    if (!redChestList.empty()) {
        redKeyChest = redChestList[rand() % redChestList.size()];
    }

    if (monsterLevel == 3 && !redChestList.empty()) {
        swordChest = redChestList[rand() % redChestList.size()];
    }

    int greenChestPotion = greenPotionsTotal[monsterLevel - 1];
    int redChestPotion = redPotionsTotal[monsterLevel - 1];

    for (Chest* chest : greenChestList) {
        if (chest == greenKeyChest) {
            chest->hasKey = true;
        }
        else if (greenChestPotion > 0) {
            chest->hasPotion = true;
            greenChestPotion--;
        }
        else {
            chest->gold = 50;
        }
    }

    for (Chest* chest : redChestList) {
        if (chest == swordChest) {
            chest->hasSword = true;
        }

        if (chest == redKeyChest) {
            chest->hasKey = true;
        }
        else if (redChestPotion > 0) {
            chest->hasPotion = true;
            redChestPotion--;
        }
        else {
            chest->gold = 50;
        }
    }
}


bool isLOSunblocked(int x, int y) {
    for (auto& wall : wallPositionList) {
        if (x == wall[0] && y == wall[1]) {
            return false;
        }
    }
    return true;
}

bool checkLineOfSight(int monsterX, int monsterY) {
    losArray.clear();

    int x0 = heroStats.x;
    int y0 = heroStats.y;
    int x1 = monsterX;
    int y1 = monsterY;

    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int err = (dx > dy ? dx : -dy) / 2;

    int break50 = 0;
    while (true) {
        if (break50++ > 50) {
            std::cerr << "LOS infinite loop broken\n";
            break;
        }

        if (x0 == x1 && y0 == y1) break;

        if (err > -dx) {
            err -= dy;
            x0 += sx;
        }

        if (x0 == x1 && y0 == y1) break;

        if (err > -dx) {
            losArray.push_back({ x0, y0 });
        }

        if (err < dy) {
            err += dx;
            y0 += sy;
        }

        if (x0 == x1 && y0 == y1) break;

        losArray.push_back({ x0, y0 });
    }

    unblocked = true;
    for (auto& pos : losArray) {
        if (!isLOSunblocked(pos[0], pos[1])) {
            unblocked = false;
            break;
        }
    }

    return unblocked;
}


struct Node {
    int thisNodeX;
    int thisNodeY;
    float fScore;
    int gScore;
    int prevX;
    int prevY;
};

static bool isOnList(const std::vector<Node>& list, int x, int y) {
    for (const auto& node : list) {
        if (node.thisNodeX == x && node.thisNodeY == y) {
            return true;
        }
    }
    return false;
}

static bool isWallForPath(int x, int y) {
    for (auto& wall : wallPositionList) {
        if (x == wall[0] && y == wall[1]) {
            return true;
        }
    }

    for (Door* door : doorList) {
        if (door->x == x && door->y == y && !door->open) {
            return true;
        }
    }

    return false;
}

std::vector<std::vector<int>> findShortestPath(
    int startX, int startY, int targetX, int targetY)
{
    Node currentNode = { startX, startY, 999.0f, 0, -1, -1 };

    std::vector<Node> openList;
    std::vector<Node> closedList;
    openList.push_back(currentNode);

    while (!openList.empty()) {
        int nx[4] = {
            currentNode.thisNodeX,
            currentNode.thisNodeX + 1,
            currentNode.thisNodeX,
            currentNode.thisNodeX - 1
        };

        int ny[4] = {
            currentNode.thisNodeY - 1,
            currentNode.thisNodeY,
            currentNode.thisNodeY + 1,
            currentNode.thisNodeY
        };

        for (int i = 0; i < 4; i++) {
            if (isWallForPath(nx[i], ny[i])) continue;
            if (isOnList(closedList, nx[i], ny[i])) continue;
            if (isOnList(openList, nx[i], ny[i])) continue;

            int gScore = currentNode.gScore + 1;
            float fX = static_cast<float>(nx[i] - targetX);
            float fY = static_cast<float>(ny[i] - targetY);
            float fScore = std::sqrt(fX * fX + fY * fY) + gScore;

            openList.push_back({
                nx[i],
                ny[i],
                fScore,
                gScore,
                currentNode.thisNodeX,
                currentNode.thisNodeY
                });
        }

        std::sort(openList.begin(), openList.end(),
            [](const Node& a, const Node& b) {
                return a.fScore < b.fScore;
            });

        closedList.push_back(currentNode);
        currentNode = openList.front();
        openList.erase(openList.begin());

        if (currentNode.thisNodeX == targetX && currentNode.thisNodeY == targetY) {
            std::vector<std::vector<int>> path;
            path.push_back({ currentNode.thisNodeX, currentNode.thisNodeY });

            int px = currentNode.prevX;
            int py = currentNode.prevY;

            for (int i = 0; i < currentNode.gScore; i++) {
                bool found = false;

                for (const auto& node : closedList) {
                    if (node.thisNodeX == px && node.thisNodeY == py) {
                        path.push_back({ node.thisNodeX, node.thisNodeY });
                        px = node.prevX;
                        py = node.prevY;
                        found = true;
                        break;
                    }
                }

                if (!found) break;
            }

            std::reverse(path.begin(), path.end());
            return path;
        }
    }

    return {};
}


static bool isNotAMonster(Monster* specimen) {
    for (auto& monster : monsterList) {
        if (monster.get() == specimen) continue;

        if (monster->x == destinationX &&
            monster->y == destinationY &&
            monster->alive &&
            !monster->open) {
            return false;
        }
    }

    return true;
}

static std::vector<int> getShuffledDirections() {
    std::vector<int> dirs = { 1, 2, 3, 4 };

    for (int i = static_cast<int>(dirs.size()) - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(dirs[i], dirs[j]);
    }

    return dirs;
}

static void monsterDestination(int input, Monster* specimen) {
    switch (input) {
    case 1:
        destinationX = specimen->x; destinationY = specimen->y + 1;
        break;
    case 2:
        destinationX = specimen->x; destinationY= specimen->y - 1;
        break;
    case 3:
        destinationX = specimen->x - 1; destinationY =specimen->y;
        break;
    case 4:
        destinationX = specimen->x + 1; destinationY= specimen->y;
        break;
    }
}

static void tryMove(Monster* specimen) {
    if (isNotAWall() && isNotAMonster(specimen)) {
        specimen->x = destinationX;
        specimen->y = destinationY;
        specimen->swapDestination = std::nullopt;
    }
    else {
        specimen->swapDestination = std::make_pair(destinationX, destinationY);
    }
}


void resolveSwap() {
    for (Monster* a : mobList) {
        if (!a->swapDestination) continue;

        for (Monster* b : mobList) {
            if (!b->swapDestination) continue;
            if (a == b) continue;

            bool aWantsB =
                a->swapDestination->first == b->x &&
                a->swapDestination->second == b->y;

            bool bWantsA =
                b->swapDestination->first == a->x &&
                b->swapDestination->second == a->y;

            if (aWantsB && bWantsA) {
                std::swap(a->x, b->x);
                std::swap(a->y, b->y);
                a->swapDestination = std::nullopt;
                b->swapDestination = std::nullopt;
            }
        }
    }
}


void attemptToMoveMonster(Monster* specimen) {
    if (escapedown) return;
    if (!specimen->alive || specimen->speed <= 0) return;

    if (checkLineOfSight(specimen->x, specimen->y) &&
        specimen->image != SpriteName::Witch) {

        specimen->heroLastSeenAt = std::make_pair(heroStats.x, heroStats.y);

        auto path = findShortestPath(
            specimen->x,
            specimen->y,
            heroStats.x,
            heroStats.y
        );

        if (path.empty()) return;

        path.erase(path.begin());

        if (!path.empty()) {
            destinationX = path[0][0]; 
            destinationY = path[0][1];

            if (isNotAWall() && isNotAMonster(specimen)) {
                specimen->x = destinationX;
                specimen->y = destinationY;
                path.erase(path.begin());
                specimen->swapDestination = std::nullopt;
            }
            else {
                specimen->swapDestination = std::make_pair(destinationX, destinationY);
            }
        }

        specimen->path = path;
    }
    else if (specimen->heroLastSeenAt) {
        auto [lastX, lastY] = *specimen->heroLastSeenAt;

        if (specimen->x == lastX && specimen->y == lastY) {
            specimen->heroLastSeenAt = std::nullopt;
            specimen->path.clear();
            return;
        }

        auto chaseRoute = findShortestPath(specimen->x, specimen->y, lastX, lastY);

        if (chaseRoute.empty()) {
            specimen->heroLastSeenAt = std::nullopt;
            return;
        }

        chaseRoute.erase(chaseRoute.begin());

        if (!chaseRoute.empty()) {
            destinationX = chaseRoute[0][0];
            destinationY = chaseRoute[0][1];
            tryMove(specimen);
        }
    }
    else if (!specimen->patrolPath.empty()) {
        auto& target = specimen->patrolPath[specimen->patrolIndex];

        if (specimen->x == target[0] && specimen->y == target[1]) {
            specimen->patrolIndex =
                (specimen->patrolIndex + 1) % static_cast<int>(specimen->patrolPath.size());
        }

        auto& nextTarget = specimen->patrolPath[specimen->patrolIndex];
        auto patrolRoute = findShortestPath(
            specimen->x,
            specimen->y,
            nextTarget[0],
            nextTarget[1]
        );

        if (patrolRoute.empty()) return;

        patrolRoute.erase(patrolRoute.begin());

        if (!patrolRoute.empty()) {
            destinationX = patrolRoute[0][0];
            destinationY = patrolRoute[0][1];
            tryMove(specimen);
        }
    }
    else {
        for (int dir : getShuffledDirections()) {
            monsterDestination(dir, specimen);
            tryMove(specimen);
            break;
        }
    }
}


void assignKey() {
    if (witchList.empty()) return;

    Monster* luckyWitch = witchList[rand() % witchList.size()];

    for (Monster* witch : witchList) {
        witch->hasKey = (witch == luckyWitch);
    }
}

void checkIfBattleForMonsters() {
    for (auto& monster : monsterList) {
        if (heroStats.x == monster->x &&
            heroStats.y == monster->y &&
            monster->alive &&
            monster->speed > 0) {
            battle(*monster);
        }
    }
}