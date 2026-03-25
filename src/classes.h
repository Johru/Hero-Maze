#pragma once

#include <optional>
#include <utility>
#include <vector>

#include "sprites.h"

class Monster {
public:
    int x = 1;
    int y = 0;
    SpriteName image = SpriteName::Boss;
    int HP = 0;
    int DP = 0;
    int SP = 0;
    bool alive = true;
    bool hasKey = false;
    int speed = 1;
    bool isDoor = false;
    bool isChest = false;
    bool open = false;
    int patrolIndex = 0;

    std::vector<std::vector<int>> path;
    std::vector<std::vector<int>> patrolPath;

    std::optional<std::pair<int, int>> swapDestination = std::nullopt;
    std::optional<std::pair<int, int>> heroLastSeenAt = std::nullopt;

    virtual ~Monster() = default;

    void pickASpot(int newX, int newY);
    virtual void init();
};

class Skeleton : public Monster {
public:
    void init() override;
};

class Guard : public Monster {
public:
    void init() override;
};

class Witch : public Monster {
public:
    void init() override;
};

class Door : public Monster {
public:
    Door();
    void init() override;
};

class Chest : public Monster {
public:
    int gold = 0;
    bool hasPotion = false;
    bool hasSword = false;

    Chest();
    void init() override;
};

class BlackDoor : public Door {
public:
    void init() override;
};

class GreenChest : public Chest {
public:
    void init() override;
};

class RedChest : public Chest {
public:
    void init() override;
};

class GreenDoor : public Door {
public:
    void init() override;
};

class RedDoor : public Door {
public:
    void init() override;
};