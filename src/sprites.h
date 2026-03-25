#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <string>

enum class SpriteName {
    Floor, Wall,
    HeroUp, HeroDown, HeroLeft, HeroRight,
    Skeleton, Boss, Blood, Key, YouDied, Potion,
    BlackDoor, DoorOpen, Guard, Witch,
    GreenDoor, GreenDoorOpen, GreenChest, GreenChestOpen,
    RedDoor, RedDoorOpen, RedChest, RedChestOpen,
    GreenKey, RedKey, BlueKey,
    PButton, PdButton, Square, Space, Spaced,
    Up, Upd, Down, Downd, Left, Leftd, Right, Rightd,
    Escape, Escaped, Pause, Unpause,
    Sword, Sword2, Sword3,
    HeartFrame, HeartFill, HeartMask,
    InnerCornerLeftTop, InnerCornerRightTop,
    InnerCornerLeftBottom, InnerCornerRightBottom,
    OuterCornerLeftTop, OuterCornerRightTop,
    OuterCornerLeftBottom, OuterCornerRightBottom,
    OuterEdgeTop, OuterEdgeBottom, OuterEdgeLeft, OuterEdgeRight,
    InnerEdgeTop, InnerEdgeBottom, InnerEdgeLeft, InnerEdgeRight,
    InnerBackground, OuterBackground, OrnamentShield, SquareFrame,
    OverkillOffSmall, OverkillOffMedium, OverkillOffLarge,
    OverkillOnSmall, OverkillOnMedium, OverkillOnLarge,
    Gold, Score, Wasd,
};

bool loadSprites(SDL_Renderer* renderer);

SDL_Texture* getSprite(SpriteName name);

void freeSprites();
