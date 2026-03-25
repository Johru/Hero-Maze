#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <vector>

extern int  scrollingModifierX;
extern int  scrollingModifierY;
extern bool pdown;
extern bool spacedown;
extern bool leftdown;
extern bool rightdown;
extern bool updown;
extern bool downdown;
extern bool escapedown;
extern bool escapeanim;
extern std::vector<int> scoreArray;
extern int deathCount;

enum class GameState { Playing, Paused, Dead, Finale };
extern GameState gameState;