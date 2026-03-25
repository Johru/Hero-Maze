#include "variables.h"
#include "utility.h"
#include "index.h"
#include "sprites.h"
#include "hero.h"
#include "monster.h"
#include "mapRender.h"
#include "mapgeneration.h"
#include "setup.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>

// ── global state ─────────────────────────────────────────────────────
int  scrollingModifierX = 0;
int  scrollingModifierY = 0;
bool pdown = false;
bool spacedown = false;
bool leftdown = false;
bool rightdown = false;
bool updown = false;
bool downdown = false;
bool escapedown = false;
bool escapeanim = false;
int  deathCount = 0;

GameState gameState = GameState::Playing;

std::vector<int> scoreArray = { 0, 0, 0, 0, 0 };

// ── timing ───────────────────────────────────────────────────────────
static Uint32 lastUpdate = 0;
static Uint32 lastMonsterTick = 0;
static const int FPS = 60;

// ── SDL globals ──────────────────────────────────────────────────────
static SDL_Window* window = nullptr;
static SDL_Renderer* renderer = nullptr;
static TTF_Font* font = nullptr;

// ── score persistence (replaces localStorage) ────────────────────────
static const std::string SCORE_FILE = "scores.txt";
static const std::string DEATHS_FILE = "deaths.txt";

static void saveScores() {
    std::ofstream f(SCORE_FILE);
    for (int s : scoreArray) f << s << "\n";
}

static void loadScores() {
    std::ifstream f(SCORE_FILE);
    if (!f) return;
    for (int i = 0; i < 5; i++) {
        if (!(f >> scoreArray[i])) break;
    }
}

static void saveDeaths() {
    std::ofstream f(DEATHS_FILE);
    f << deathCount;
}

static void loadDeaths() {
    std::ifstream f(DEATHS_FILE);
    if (f) f >> deathCount;
}

// ── speed helpers ────────────────────────────────────────────────────
static void increaseSpeed() {
    if (moveEveryXMs > moveEveryXMsMinimum) {
        updateSpeed(moveEveryXMsIncrement);
        writeGameLog("Monster Level Increases. Monsters now move faster!");
    }
    else {
        writeGameLog("Monster Level increases. Maximum speed reached.");
    }
}

// ── score calculation ────────────────────────────────────────────────
static void determineScore() {
    heroStats.highscore =
        heroStats.gold +
        heroStats.currentHP * 10 +
        heroStats.hasPotion * 150 +
        heroStats.currentXP * 3 +
        heroStats.level * 30;
}

static void setScore() {
    determineScore();
    scoreArray.push_back(heroStats.highscore);
    std::sort(scoreArray.begin(), scoreArray.end(), std::greater<int>());
    if ((int)scoreArray.size() > 5) scoreArray.resize(5);
    saveScores();
}

// ── game state transitions ───────────────────────────────────────────
static void restartGame() {
    heroInit();
    resetMonstersLevel();
    gameState = GameState::Playing;
    setMapSize();
    emptyMapLists();
    instantiateSetupArrays();
    pushBoundariesToWallList();
    resetMonsters();
    lastMonsterTick = SDL_GetTicks();
    scrollingModifierX = 0;
    scrollingModifierY = 0;
    assignKey();
}

static void enterDeadState() {
    deathCount++;
    saveDeaths();
    writeGameLog("YOU DIED");
    writeGameLog("Deaths so far: " + std::to_string(deathCount));
    gameState = GameState::Dead;
}

static void enterFinaleState() {
    setScore();
    gameState = GameState::Finale;
}

static void checkVictoryConditions() {
    // find a blackdoor at hero position
    bool atBlackDoor = false;
    for (auto& m : monsterList) {
        if (m->image == SpriteName::BlackDoor &&
            heroStats.x == m->x &&
            heroStats.y == m->y) {
            atBlackDoor = true;
            break;
        }
    }

    if (!atBlackDoor || !heroStats.hasKey) return;

    increaseMapLevel();
    if (monsterLevel > 3) {
        enterFinaleState();
        return;
    }

    increaseSpeed();
    setMapSize();
    emptyMapLists();
    instantiateSetupArrays();
    pushBoundariesToWallList();
    resetMonsters();
    lastMonsterTick = SDL_GetTicks();
    scrollingModifierX = 0;
    scrollingModifierY = 0;
    assignKey();
}

static void checkIfHeroDead() {
    if (heroStats.currentHP < 1)
        enterDeadState();
}

// ── monster tick ─────────────────────────────────────────────────────
static void tickController() {
    if (heroStats.currentHP < 1) return;
    for (auto& specimen : monsterList)
        attemptToMoveMonster(specimen.get());
    resolveSwap();
}

// ── input ────────────────────────────────────────────────────────────
static void handleKeyDown(SDL_Keycode key) {
    // escape always works
    if (key == SDLK_ESCAPE) {
        if (!escapedown) {
            escapedown = true;
            escapeanim = true;
            writeGameLog("Game is paused");
        }
        else {
            escapedown = false;
            escapeanim = true;
            writeGameLog("Game is resumed");
        }
        return;
    }

    // space to restart on dead/finale screens
    if (key == SDLK_SPACE) {
        if (gameState == GameState::Dead || gameState == GameState::Finale) {
            restartGame();
            return;
        }
    }

    // gameplay keys blocked when dead or paused
    if (heroStats.currentHP < 1) return;
    if (escapedown) return;

    switch (key) {
    case SDLK_DOWN:
    case SDLK_s:
        heroStats.facing = SpriteName::HeroDown;
        if (attemptToMoveHero()) {
            heroStats.y++;
            if (heroStats.y > 5 && heroStats.y < mapSize - 4) scrollingModifierY++;
        }
        downdown = true;
        break;

    case SDLK_UP:
    case SDLK_w:
        heroStats.facing = SpriteName::HeroUp;
        if (attemptToMoveHero()) {
            heroStats.y--;
            if (heroStats.y > 4 && heroStats.y < mapSize - 5) scrollingModifierY--;
        }
        updown = true;
        break;

    case SDLK_LEFT:
    case SDLK_a:
        heroStats.facing = SpriteName::HeroLeft;
        if (attemptToMoveHero()) {
            heroStats.x--;
            if (heroStats.x > 4 && heroStats.x < mapSize - 5) scrollingModifierX--;
        }
        leftdown = true;
        break;

    case SDLK_RIGHT:
    case SDLK_d:
        heroStats.facing = SpriteName::HeroRight;
        if (attemptToMoveHero()) {
            heroStats.x++;
            if (heroStats.x > 5 && heroStats.x < mapSize - 4) scrollingModifierX++;
        }
        rightdown = true;
        break;

    case SDLK_p:
        if (heroStats.hasPotion > 0) {
            int originalHP = heroStats.currentHP;
            heroStats.currentHP = std::min(heroStats.currentHP + 10, heroStats.maxHP);
            heroStats.hasPotion--;
            writeGameLog("Potion restored " +
                std::to_string(heroStats.currentHP - originalHP) + " HP");
        }
        else {
            writeGameLog("You dont have a potion.");
        }
        pdown = true;
        break;

    case SDLK_SPACE:
        heroStats.overKill = !heroStats.overKill;
        spacedown = true;
        break;

    default: break;
    }
}

static void handleKeyUp(SDL_Keycode key) {
    switch (key) {
    case SDLK_p:       pdown = false; break;
    case SDLK_SPACE:   spacedown = false; break;
    case SDLK_UP:
    case SDLK_w:       updown = false; break;
    case SDLK_DOWN:
    case SDLK_s:       downdown = false; break;
    case SDLK_RIGHT:
    case SDLK_d:       rightdown = false; break;
    case SDLK_LEFT:
    case SDLK_a:       leftdown = false; break;
    case SDLK_ESCAPE:  escapeanim = false; break;
    default: break;
    }
}

// ── render ───────────────────────────────────────────────────────────
static void updateGameState() {
    clearCanvas(renderer);

    switch (gameState) {
    case GameState::Playing:
        renderFloor(renderer);
        renderWalls(renderer);
        printstats(renderer, font);
        renderAllMonsters(renderer);
        setHeroLevel();
        renderHero(renderer);
        checkIfBattleForMonsters();
        checkIfHeroDead();
        determineScore();
        checkVictoryConditions();
        break;

    case GameState::Paused:
        renderFloor(renderer);
        renderWalls(renderer);
        renderAllMonsters(renderer);
        renderHero(renderer);
        renderPauseScreen(renderer, font);
        break;

    case GameState::Dead:
        renderDeathScreen(renderer, font);
        break;

    case GameState::Finale:
        renderFinaleScreen(renderer, font);
        break;
    }

    SDL_RenderPresent(renderer);
}

// ── main ─────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    srand((unsigned)time(nullptr));

    // init SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL init failed: " << SDL_GetError() << "\n";
        return 1;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        std::cerr << "SDL_image init failed: " << IMG_GetError() << "\n";
        return 1;
    }
    if (TTF_Init() < 0) {
        std::cerr << "SDL_ttf init failed: " << TTF_GetError() << "\n";
        return 1;
    }

    // get display size for fullscreen
    SDL_DisplayMode dm;
    SDL_GetCurrentDisplayMode(0, &dm);
    computeLayout(dm.w, dm.h);

    window = SDL_CreateWindow(
        "Hero Maze",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        canvasWidth, canvasHeight,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_FULLSCREEN_DESKTOP
    );
    if (!window) { std::cerr << "Window failed: " << SDL_GetError() << "\n"; return 1; }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) { std::cerr << "Renderer failed: " << SDL_GetError() << "\n"; return 1; }

    // load font - place a .ttf file in your assets folder
    std::string fontPath = std::string(CMAKE_SOURCE_DIR) + "/assets/font.ttf";
    font = TTF_OpenFont(fontPath.c_str(), fontSize);
    if (!font) { std::cerr << "Font failed: " << TTF_GetError() << "\n"; return 1; }

    // load sprites
    if (!loadSprites(renderer)) {
        std::cerr << "Some sprites failed to load\n";
    }

    // load persistent data
    loadScores();
    loadDeaths();

    // initial setup
    setup();
    lastUpdate = SDL_GetTicks();
    lastMonsterTick = SDL_GetTicks();

    // game loop
    bool running = true;
    SDL_Event event;

    while (running) {
        // event handling
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;
            case SDL_KEYDOWN:
                handleKeyDown(event.key.keysym.sym);
                break;
            case SDL_KEYUP:
                handleKeyUp(event.key.keysym.sym);
                break;
            case SDL_WINDOWEVENT:
                if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
                    computeLayout(event.window.data1, event.window.data2);
                    SDL_RenderSetLogicalSize(renderer, canvasWidth, canvasHeight);
                }
                break;
            }
        }

        // monster tick - replaces setInterval(tickController, moveEveryXMs)
        Uint32 now = SDL_GetTicks();
        if ((int)(now - lastMonsterTick) >= moveEveryXMs) {
            tickController();
            lastMonsterTick = now;
        }

        // render at 60fps
        if ((int)(now - lastUpdate) >= 1000 / FPS) {
            updateGameState();
            lastUpdate = now;
        }
    }

    // cleanup
    freeSprites();
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}