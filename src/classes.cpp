#include "classes.h"
#include "setup.h"
#include "variables.h"

void Monster::pickASpot(int newX, int newY) {
    x = newX;
    y = newY;
}

void Monster::init() {
    alive = true;
    HP = 15 + 5 * monsterLevel;
    DP = 3 + monsterLevel;
    SP = 5 + monsterLevel;
}

void Skeleton::init() {
    image = SpriteName::Skeleton;
    alive = true;
    HP = 10;
    DP = 1;
    SP = 2;
}

void Guard::init() {
    image = SpriteName::Guard;
    alive = true;
    HP = 12 + monsterLevel * 2;
    DP = 2 + monsterLevel;
    SP = 4 + monsterLevel;
}

void Witch::init() {
    image = SpriteName::Witch;
    alive = true;
    HP = 5;
    DP = 0;
    SP = 3;
}

Door::Door() {
    speed = 0;
    isDoor = true;
}

void Door::init() {
    alive = true;
    HP = 0;
    DP = 0;
    SP = 0;
}

Chest::Chest() {
    speed = 0;
    isChest = true;
}

void Chest::init() {
    alive = true;
    HP = 0;
    DP = 0;
    SP = 0;

    gold = 0;
    hasPotion = false;
    hasSword = false;
    hasKey = false;
    open = false;
}

void BlackDoor::init() {
    Door::init();
    image = SpriteName::BlackDoor;
    pickASpot(mapSize, mapSize);
}

void GreenChest::init() {
    Chest::init();
    image = SpriteName::GreenChest;
}

void RedChest::init() {
    Chest::init();
    image = SpriteName::RedChest;
}

void GreenDoor::init() {
    Door::init();
    image = SpriteName::GreenDoor;
}

void RedDoor::init() {
    Door::init();
    image = SpriteName::RedDoor;
}