#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

void clearCanvas(SDL_Renderer* renderer);
void renderFloor(SDL_Renderer* renderer);
void renderWalls(SDL_Renderer* renderer);
void renderHeart(SDL_Renderer* renderer, int heartX, int heartY, int heartW, int heartH);
void renderFinaleScreen(SDL_Renderer* renderer, TTF_Font* font);
void renderDeathScreen(SDL_Renderer* renderer, TTF_Font* font);
void renderPauseScreen(SDL_Renderer* renderer, TTF_Font* font);
void printstats(SDL_Renderer* renderer, TTF_Font* font);