
#include "hero.h"
#include "variables.h"
#include "utility.h"
#include "sprites.h"
#include "index.h"
#include "mapgeneration.h"
#include "setup.h"

HeroStats heroStats;

void heroInit() {
    heroStats.x = 1;
    heroStats.y = 1;
    heroStats.hasKey = false;
    heroStats.hasGreenKey = false;
    heroStats.hasRedKey = false;
    heroStats.hasBlueKey = false;
    heroStats.hasSword = false;
    heroStats.hasPotion = 0;
    heroStats.facing = SpriteName::HeroDown;
    heroStats.level = 1;
    heroStats.gold = 0;
    heroStats.neededXP = heroXpArray[heroStats.level];
    heroStats.currentXP = 0;
    heroStats.maxHP = 20;
    heroStats.currentHP = 20;
    heroStats.DP = 3;
    heroStats.SP = 5;
    heroStats.overKillPoints = 0;
    heroStats.overKill = false;
    heroStats.killedBy = "";
    heroStats.damageDealt = 0;
    heroStats.enemiesKilled = 0;
    heroStats.damageReceived = 0;
}

void increaseMapLevel() {
    heroStats.x = 1;
    heroStats.y = 1;
    heroStats.hasKey = false;
    heroStats.hasGreenKey = false;
    heroStats.hasRedKey = false;
    monsterLevel++;
}

void renderHero(SDL_Renderer* renderer) {
    SDL_Texture* tex = getSprite(heroStats.facing);
    SDL_Rect dst = {
        (heroStats.x - 1 - scrollingModifierX) * tileWidth,
        (heroStats.y - 1 - scrollingModifierY) * tileWidth,
        tileWidth,
        tileWidth
    };
    SDL_RenderCopy(renderer, tex, nullptr, &dst);
}

void makeDestination() {
    switch (heroStats.facing) {
    case SpriteName::HeroDown:  destinationX = heroStats.x;     destinationY = heroStats.y + 1; break;
    case SpriteName::HeroUp:    destinationX = heroStats.x;     destinationY = heroStats.y - 1; break;
    case SpriteName::HeroLeft:  destinationX = heroStats.x - 1; destinationY = heroStats.y;     break;
    case SpriteName::HeroRight: destinationX = heroStats.x + 1; destinationY = heroStats.y;     break;
    default: break;
    }
}

void checkIfBattle() {
    for (auto& monster : monsterList) {  
        if (destinationX == monster->x &&
            destinationY == monster->y &&
            monster->alive &&
            monster->speed > 0) {
            battle(*monster);
        }
    }
}

bool heroHasMatchingKey(Monster& door) {
    switch (door.image) {
    case SpriteName::BlackDoor:
        if (heroStats.hasKey) return true;
        writeGameLog("You don't have the Black Key!");
        return false;

    case SpriteName::GreenDoor:
        if (heroStats.hasGreenKey) {
            door.image = SpriteName::GreenDoorOpen;
            door.open = true;
            return true;
        }
        writeGameLog("You don't have the green key!");
        return false;

    case SpriteName::RedDoor:
        if (heroStats.hasRedKey) {
            door.image = SpriteName::RedDoorOpen;
            door.open = true;
            return true;
        }
        writeGameLog("You don't have the red key!");
        return false;

    case SpriteName::RedDoorOpen:
    case SpriteName::GreenDoorOpen:
        return true;

    default:
        return true;
    }
}

bool blockIfDoor() {
    for (Monster* door : doorList) {
        if (destinationX == door->x && destinationY == door->y) {
            if (!heroHasMatchingKey(*door)) return true;
        }
    }
    return false;
}

void checkChest() {
    for (Chest* chest : chestList) {
        if (destinationX != chest->x || destinationY != chest->y) continue;

        if (chest->hasKey && chest->image == SpriteName::GreenChest) {
            heroStats.hasGreenKey = true;
            writeGameLog("You obtained the green key.");
        }
        if (chest->hasSword) {
            heroStats.hasSword = true;
            chest->hasSword = false;
            heroStats.SP += 5;
            writeGameLog("You obtained the legendary Gigachad Sword.");
        }
        if (chest->hasKey && chest->image == SpriteName::RedChest) {
            heroStats.hasRedKey = true;
            writeGameLog("You obtained the red key.");
        }
        if (chest->hasPotion) {
            heroStats.hasPotion++;
            writeGameLog("You found a potion.");
            chest->hasPotion = false;
        }
        if (chest->gold > 0) {
            heroStats.gold += chest->gold;
            chest->gold = 0;
            writeGameLog("You found 50 gold.");
        }

        if (chest->image == SpriteName::GreenChest) chest->image = SpriteName::GreenChestOpen;
        if (chest->image == SpriteName::RedChest)   chest->image = SpriteName::RedChestOpen;
    }
}

bool attemptToMoveHero() {
    makeDestination();
    checkIfBattle();
    if (blockIfDoor()) return false;
    checkChest();
    return isNotAWall();
}

void setHeroLevel() {
    if (heroStats.currentXP >= heroStats.neededXP) {
        heroStats.level++;
        if (heroStats.level > 1) writeGameLog("You leveled up.");
        heroStats.currentXP -= heroStats.neededXP;
        heroStats.neededXP = heroXpArray[heroStats.level];
        int hpBoost = d6(1);
        heroStats.maxHP += hpBoost;
        heroStats.currentHP += hpBoost;
        heroStats.DP += 1;
        heroStats.SP += 2;
    }
}

