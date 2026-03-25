#include "variables.h"
#include <cmath> 

int monsterLevel = 1;
int tileWidth = 65;
int gridWidth = 0;
int gridHeight = 0;
int canvasWidth = 0;
int canvasHeight = 0;
int uiPanelX = 0;
int uiPanelY = 0;
int uiPanelWidth = 0;
int uiPanelHeight = 0;
int dpadWidth = 150;
int statsWidth = 0;

int moveEveryXMs = 2000;
int moveEveryXMsInitial = 2000;
int moveEveryXMsIncrement = 750;
int moveEveryXMsMinimum = 500;

int fontSize = 0;
int mediumFontSize = 0;
int smallFontSize = 0;

std::vector<int> heroXpArray = { 0, 2, 6, 10, 14, 18, 28, 35, 43, 52, 72 };

int destinationX = 0;
int destinationY = 0;

void computeLayout(int windowWidth, int windowHeight) {
    int availableWidth = (int)(windowWidth * (1.0f - UI_PANEL_RATIO)) - CANVAS_OFFSET * 2;
    int availableHeight = windowHeight - CANVAS_OFFSET * 2;

    int tileByWidth = availableWidth / GRID_COLS;
    int tileByHeight = availableHeight / GRID_ROWS;
    tileWidth = std::min(tileByWidth, tileByHeight);

    gridWidth = tileWidth * GRID_COLS;
    gridHeight = tileWidth * GRID_ROWS;
    canvasWidth = gridWidth + (int)(windowWidth * UI_PANEL_RATIO);
    canvasHeight = gridHeight;
    uiPanelWidth = (int)(windowWidth * UI_PANEL_RATIO);
    uiPanelHeight = gridHeight;
    uiPanelX = gridWidth;
    uiPanelY = 0;

    fontSize = (int)(tileWidth * 0.27f);
    mediumFontSize = (int)(tileWidth * 0.24f);
    smallFontSize = (int)(tileWidth * 0.2f);
}


void updateSpeed(int speedChange) { moveEveryXMs -= speedChange; }
void resetSpeed(int newSpeed) { moveEveryXMs = newSpeed; }
void updateMonstersLevel(int increment) { monsterLevel += increment; }
void resetMonstersLevel() { monsterLevel = 1; }
