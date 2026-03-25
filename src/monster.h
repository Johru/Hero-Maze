#pragma once
#include <vector>
#include "classes.h"
#include "sprites.h"

extern std::vector<std::vector<int>> losArray;
extern bool unblocked;

void renderAllMonsters(SDL_Renderer* renderer);
void renderMonster(SDL_Renderer* renderer, Monster* specimen);
void renderDeadMonster(SDL_Renderer* renderer, Monster* specimen);
void resetMonsters();
void assignKey();
void checkIfBattleForMonsters();
void resolveSwap();
void attemptToMoveMonster(Monster* specimen);
bool checkLineOfSight(int monsterX, int monsterY);
std::vector<std::vector<int>> findShortestPath(int startX, int startY, int targetX, int targetY);
bool isLOSunblocked(int x, int y);