
#pragma once
#include <string>
#include "classes.h"
#include "sprites.h"

struct HeroStats {
    int x = 1;
    int y = 1;
    SpriteName facing = SpriteName::HeroDown;
    int level = 1;
    int maxHP = 20;
    int currentHP = 20;
    int DP = 3;
    int SP = 5;
    bool hasKey = false;
    int hasPotion = 0;
    bool hasGreenKey = false;
    bool hasRedKey = false;
    bool hasBlueKey = false;
    bool hasSword = false;
    int overKillPoints = 0;
    bool overKill = false;
    int neededXP = 0;
    int currentXP = 0;
    int gold = 0;
    int highscore = 0;
    std::string killedBy = "";
    int damageDealt = 0;
    int damageReceived = 0;
    int enemiesKilled = 0;
};

extern HeroStats heroStats;

void heroInit();
void increaseMapLevel();
void renderHero(SDL_Renderer* renderer);
bool attemptToMoveHero();
bool blockIfDoor();
void checkChest();
bool heroHasMatchingKey(Monster& door);
void makeDestination();
void checkIfBattle();
void setHeroLevel();
void checkIfHeroDead();