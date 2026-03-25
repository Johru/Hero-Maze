#pragma once
#include <SDL2/SDL.h>
#include <vector>

constexpr int GRID_COLS = 10;
constexpr int GRID_ROWS = 10;
constexpr float UI_PANEL_RATIO = 0.37f;
constexpr float CONTROLLER_RATIO = 0.35f;
constexpr float DPAD_RATIO = 0.4f;
constexpr float ACTION_RATIO = 0.6f;
constexpr int CANVAS_MARGIN = 20;
constexpr int CANVAS_BORDER = 1;
constexpr int CANVAS_OFFSET = CANVAS_MARGIN + CANVAS_BORDER;

extern int monsterLevel;
extern int tileWidth;
extern int gridWidth;
extern int gridHeight;
extern int canvasWidth;
extern int canvasHeight;
extern int uiPanelX;
extern int uiPanelY;
extern int uiPanelWidth;
extern int uiPanelHeight;
extern int dpadWidth;
extern int statsWidth;

extern int moveEveryXMs;           
extern int moveEveryXMsInitial;
extern int moveEveryXMsIncrement;
extern int moveEveryXMsMinimum;

extern int fontSize;
extern int mediumFontSize;
extern int smallFontSize;

extern std::vector<int> heroXpArray;

extern int destinationX;
extern int destinationY;


void computeLayout(int windowWidth, int windowHeight);
void updateSpeed(int speedChange);
void resetSpeed(int newSpeed);
void updateMonstersLevel(int increment);
void resetMonstersLevel();