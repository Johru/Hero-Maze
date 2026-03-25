#include "mapRender.h"
#include "variables.h"
#include "utility.h"
#include "hero.h"
#include "index.h"
#include "sprites.h"
#include "mapgeneration.h"
#include <algorithm>
#include <string>
#include <cmath>
#include <optional>

// external state from index
extern bool pdown;
extern bool spacedown;
extern int  scrollingModifierX;
extern int  scrollingModifierY;
extern std::vector<int> scoreArray;

// ── text helper ──────────────────────────────────────────────────────

static void drawText(
    SDL_Renderer* renderer,
    TTF_Font* font,
    const std::string& text,
    int x, int y,
    SDL_Color color = { 245, 222, 179, 255 })
{
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), color);
    if (!surface) return;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) return;

    int w, h;
    SDL_QueryTexture(texture, nullptr, nullptr, &w, &h);
    SDL_Rect dst = { x, y, w, h };
    SDL_RenderCopy(renderer, texture, nullptr, &dst);
    SDL_DestroyTexture(texture);
}

// helper to draw a sprite at given position and size
static void drawSprite(
    SDL_Renderer* renderer,
    SpriteName name,
    int x, int y, int w, int h)
{
    SDL_Texture* tex = getSprite(name);
    if (!tex) return;

    SDL_Rect dst = { x, y, w, h };
    SDL_RenderCopy(renderer, tex, nullptr, &dst);
}

// ── canvas ops ───────────────────────────────────────────────────────

void clearCanvas(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
}

// ── floor and walls ──────────────────────────────────────────────────

void renderFloor(SDL_Renderer* renderer) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            SDL_Rect dst = { i * tileWidth, j * tileWidth, tileWidth, tileWidth };
            SDL_RenderCopy(renderer, getSprite(SpriteName::Floor), nullptr, &dst);

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawRect(renderer, &dst);
        }
    }
}

void renderWalls(SDL_Renderer* renderer) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            for (auto& wall : wallPositionList) {
                if (wall[0] == i + scrollingModifierX + 1 &&
                    wall[1] == j + scrollingModifierY + 1) {
                    SDL_Rect dst = { i * tileWidth, j * tileWidth, tileWidth, tileWidth };
                    SDL_RenderCopy(renderer, getSprite(SpriteName::Wall), nullptr, &dst);
                }
            }
        }
    }
}

// ── heart ────────────────────────────────────────────────────────────

void renderHeart(SDL_Renderer* renderer, int heartX, int heartY, int heartW, int heartH) {
    float fillRatio = 0.0f;
    if (heroStats.maxHP > 0) {
        fillRatio = std::max(
            0.0f,
            std::min(1.0f,
                static_cast<float>(heroStats.currentHP) / static_cast<float>(heroStats.maxHP))
        );
    }

    int fillHeight = static_cast<int>(heartH * fillRatio);
    int fillY = heartY + (heartH - fillHeight);

    SDL_Rect clip = { heartX, fillY, heartW, fillHeight };
    SDL_RenderSetClipRect(renderer, &clip);
    drawSprite(renderer, SpriteName::HeartFill, heartX, heartY, heartW, heartH);
    SDL_RenderSetClipRect(renderer, nullptr);

    drawSprite(renderer, SpriteName::HeartFrame, heartX, heartY, heartW, heartH);
}

// ── section divider ──────────────────────────────────────────────────

static void drawSectionDivider(SDL_Renderer* renderer, int x, int y, int width) {
    drawSprite(renderer, SpriteName::InnerEdgeTop, x, y, width, tileWidth / 2);
}

// ── overkill sprite selection ────────────────────────────────────────

static std::optional<SpriteName> getOverkillSprite() {
    if (heroStats.overKillPoints <= 0) {
        return std::nullopt;
    }

    if (heroStats.overKillPoints > 15) {
        return heroStats.overKill
            ? std::optional<SpriteName>(SpriteName::OverkillOnLarge)
            : std::optional<SpriteName>(SpriteName::OverkillOffLarge);
    }

    if (heroStats.overKillPoints > 7) {
        return heroStats.overKill
            ? std::optional<SpriteName>(SpriteName::OverkillOnMedium)
            : std::optional<SpriteName>(SpriteName::OverkillOffMedium);
    }

    return heroStats.overKill
        ? std::optional<SpriteName>(SpriteName::OverkillOnSmall)
        : std::optional<SpriteName>(SpriteName::OverkillOffSmall);
}

// ── printstats ───────────────────────────────────────────────────────

void printstats(SDL_Renderer* renderer, TTF_Font* font) {
    const int leftRightMargin = static_cast<int>(tileWidth * 0.5f);
    const int frameSize = static_cast<int>(tileWidth * 1.1f);
    const int framePlusGap = static_cast<int>(frameSize * 1.07f);
    const int innerX = uiPanelX + leftRightMargin;
    const int innerWidth = uiPanelWidth - leftRightMargin * 2;
    SDL_Color antique = { 245, 222, 179, 255 };
    SDL_Color white = { 255, 255, 255, 255 };

    drawSprite(renderer, SpriteName::OuterBackground, uiPanelX, uiPanelY, uiPanelWidth, uiPanelHeight);
    drawSprite(renderer, SpriteName::OuterCornerLeftTop, uiPanelX, uiPanelY, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::OuterCornerRightTop, uiPanelX + uiPanelWidth - tileWidth / 3, uiPanelY, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::OuterCornerLeftBottom, uiPanelX, uiPanelY + uiPanelHeight - tileWidth / 3, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::OuterCornerRightBottom, uiPanelX + uiPanelWidth - tileWidth / 3, uiPanelY + uiPanelHeight - tileWidth / 3, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::OuterEdgeTop, uiPanelX + tileWidth / 4, uiPanelY, innerWidth + leftRightMargin, tileWidth / 4);
    drawSprite(renderer, SpriteName::OuterEdgeBottom, uiPanelX + tileWidth / 4, uiPanelY + uiPanelHeight - tileWidth / 4, innerWidth + leftRightMargin, tileWidth / 4);
    drawSprite(renderer, SpriteName::OuterEdgeLeft, uiPanelX, uiPanelY + tileWidth / 4, tileWidth / 4, uiPanelHeight - tileWidth / 2);
    drawSprite(renderer, SpriteName::OuterEdgeRight, uiPanelX + uiPanelWidth - tileWidth / 4, uiPanelY + tileWidth / 4, tileWidth / 4, uiPanelHeight - tileWidth / 2);

    // header
    int currentY = uiPanelY + static_cast<int>(tileWidth * 0.5f);
    int heartSize = static_cast<int>(tileWidth * 1.5f);
    renderHeart(renderer, innerX, currentY, heartSize, heartSize);

    int statsX = innerX + heartSize + leftRightMargin / 2;
    int statsWidth = uiPanelX + uiPanelWidth - leftRightMargin - statsX;

    drawText(renderer, font,
        "HP " + std::to_string(heroStats.currentHP) + " / " + std::to_string(heroStats.maxHP),
        statsX, currentY + fontSize, antique);

    int barY = currentY + static_cast<int>(fontSize * 2.5f);
    int barWidth = static_cast<int>(statsWidth * 0.55f);
    int barHeight = static_cast<int>(fontSize * 0.6f);
    float xpRatio = heroStats.neededXP > 0
        ? static_cast<float>(heroStats.currentXP) / heroStats.neededXP
        : 0.0f;

    drawText(renderer, font, "LVL " + std::to_string(heroStats.level), statsX, barY, antique);

    int barX = statsX + static_cast<int>(tileWidth * 0.9f);
    SDL_Rect barBg = { barX, barY - barHeight, barWidth, barHeight };
    SDL_Rect barFill = { barX, barY - barHeight, static_cast<int>(barWidth * xpRatio), barHeight };

    SDL_SetRenderDrawColor(renderer, 51, 51, 51, 255);
    SDL_RenderFillRect(renderer, &barBg);
    SDL_SetRenderDrawColor(renderer, 68, 170, 255, 255);
    SDL_RenderFillRect(renderer, &barFill);

    drawText(renderer, font,
        std::to_string(heroStats.currentXP) + " / " + std::to_string(heroStats.neededXP),
        barX + barWidth + static_cast<int>(fontSize * 0.3f), barY, antique);

    int goldY = barY + static_cast<int>(fontSize * 0.8f);
    int goldHeight = static_cast<int>(fontSize * 1.8f);
    int halfStats = statsWidth / 2;

    drawSprite(renderer, SpriteName::Gold, statsX, goldY, goldHeight, goldHeight);
    drawText(renderer, font, "Gold " + std::to_string(heroStats.gold),
        statsX + goldHeight + static_cast<int>(fontSize * 0.5f), goldY + goldHeight / 2, antique);

    drawSprite(renderer, SpriteName::Score, statsX + halfStats, goldY, goldHeight, goldHeight);
    drawText(renderer, font, "Score " + std::to_string(heroStats.highscore),
        statsX + halfStats + goldHeight + static_cast<int>(fontSize * 0.5f), goldY + goldHeight / 2, antique);

    currentY += heartSize + static_cast<int>(leftRightMargin * 0.2f);

    // inventory
    drawSectionDivider(renderer, innerX, currentY, innerWidth);
    currentY += static_cast<int>(fontSize * 2.5f);

    std::optional<SpriteName> overkillSprite = getOverkillSprite();
    SpriteName weaponSprite = heroStats.hasSword ? SpriteName::Sword2 : SpriteName::Sword;

    struct InventorySlot {
        std::optional<SpriteName> sprite;
        std::string label;
    };

    InventorySlot slots[] = {
        { heroStats.hasPotion > 0 ? std::optional<SpriteName>(SpriteName::Potion) : std::nullopt, "Potion" },
        { std::optional<SpriteName>(weaponSprite), "Weapon" },
        { overkillSprite, "Overkill" },
    };

    for (int i = 0; i < 3; i++) {
        int fx = innerX + i * framePlusGap;
        drawText(renderer, font, slots[i].label, fx, currentY - static_cast<int>(fontSize * 0.3f), antique);
        drawSprite(renderer, SpriteName::SquareFrame, fx, currentY, frameSize, frameSize);

        if (slots[i].sprite.has_value()) {
            drawSprite(renderer, *slots[i].sprite, fx, currentY, frameSize, frameSize);
        }
    }

    drawText(renderer, font, std::to_string(heroStats.hasPotion),
        innerX + static_cast<int>(framePlusGap * 0.75f), currentY + fontSize, antique);
    drawText(renderer, font, "HELP",
        innerX + innerWidth - frameSize, currentY - static_cast<int>(fontSize * 0.3f), antique);
    drawSprite(renderer, SpriteName::Escape,
        innerX + innerWidth - frameSize, currentY + static_cast<int>(fontSize * 0.2f), frameSize, frameSize);

    // buttons
    int buttonY = currentY + framePlusGap;
    drawSprite(renderer, pdown ? SpriteName::PdButton : SpriteName::PButton,
        innerX, buttonY, static_cast<int>(frameSize * 0.8f), static_cast<int>(frameSize * 0.8f));
    drawSprite(renderer, spacedown ? SpriteName::Spaced : SpriteName::Space,
        innerX + framePlusGap * 2, buttonY, static_cast<int>(frameSize * 1.5f), static_cast<int>(frameSize * 0.5f));

    currentY = buttonY + static_cast<int>(frameSize * 0.5f) + leftRightMargin / 2;

    // keys
    drawSectionDivider(renderer, innerX, currentY, innerWidth);
    currentY += tileWidth / 3 + static_cast<int>(fontSize * 0.5f);

    struct KeySlot {
        SpriteName sprite;
        bool show;
    };

    KeySlot keys[] = {
        { SpriteName::Key,      heroStats.hasKey      },
        { SpriteName::GreenKey, heroStats.hasGreenKey },
        { SpriteName::RedKey,   heroStats.hasRedKey   },
        { SpriteName::BlueKey,  heroStats.hasBlueKey  },
    };

    for (int i = 0; i < 4; i++) {
        int fx = innerX + i * framePlusGap;
        drawSprite(renderer, SpriteName::SquareFrame, fx, currentY, frameSize, frameSize);
        if (keys[i].show) {
            drawSprite(renderer, keys[i].sprite, fx, currentY, frameSize, frameSize);
        }
    }

    currentY += framePlusGap + leftRightMargin / 2;

    // game log
    int logBottom = uiPanelY + uiPanelHeight - leftRightMargin;
    int logHeight = logBottom - currentY - tileWidth / 3;

    drawSprite(renderer, SpriteName::InnerBackground, innerX, currentY, innerWidth, logHeight + tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerCornerLeftTop, innerX, currentY, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerCornerRightTop, innerX + innerWidth - tileWidth / 3, currentY, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerCornerLeftBottom, innerX, logBottom - tileWidth / 3, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerCornerRightBottom, innerX + innerWidth - tileWidth / 3, logBottom - tileWidth / 3, tileWidth / 3, tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerEdgeTop, innerX + tileWidth / 3, currentY, innerWidth - (tileWidth / 3) * 2, tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerEdgeBottom, innerX + tileWidth / 3, logBottom - tileWidth / 3, innerWidth - (tileWidth / 3) * 2, tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerEdgeLeft, innerX, currentY + tileWidth / 3, tileWidth / 3, logHeight - tileWidth / 3);
    drawSprite(renderer, SpriteName::InnerEdgeRight, innerX + innerWidth - tileWidth / 3, currentY + tileWidth / 3, tileWidth / 3, logHeight - tileWidth / 3);

    int logTextX = innerX + tileWidth / 3 + static_cast<int>(fontSize * 0.5f);
    int logTextStartY = currentY + static_cast<int>(tileWidth * 0.2f) + fontSize;

    for (int i = 0; i < 10; i++) {
        if (i >= static_cast<int>(gameLog.size())) break;
        SDL_Color color = (gameLog[i] == "YOU DIED") ? SDL_Color{ 255, 0, 0, 255 } : antique;
        drawText(renderer, font, "* " + gameLog[i],
            logTextX, logTextStartY + static_cast<int>(fontSize * 1.3f) * i, color);
    }
}

// ── finale screen ────────────────────────────────────────────────────

void renderFinaleScreen(SDL_Renderer* renderer, TTF_Font* font) {
    SDL_Color antique = { 245, 222, 179, 255 };
    int startX = canvasWidth / 2 - tileWidth * 2;
    int currentY = canvasHeight / 2 - tileWidth * 2;
    int gap = fontSize * 2;

    drawSprite(renderer, SpriteName::OuterBackground, 0, 0, canvasWidth, canvasHeight);
    drawText(renderer, font, "Thank you for Playing!", startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Score: " + std::to_string(heroStats.highscore), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Damage Dealt: " + std::to_string(heroStats.damageDealt), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Damage Received: " + std::to_string(heroStats.damageReceived), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Enemies Killed: " + std::to_string(heroStats.enemiesKilled), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "To restart, press", startX, currentY, antique);
    drawSprite(renderer, SpriteName::Space,
        startX + fontSize * 20, currentY - fontSize,
        tileWidth * 2, static_cast<int>(tileWidth * 2 / 3.7f));
    currentY += gap;
    drawText(renderer, font, "Highscores:", startX, currentY, antique); currentY += gap;

    for (int i = 0; i < 5 && i < static_cast<int>(scoreArray.size()); i++) {
        drawText(renderer, font, std::to_string(scoreArray[i]),
            startX, currentY + fontSize * 2 * i, antique);
    }
}


void renderDeathScreen(SDL_Renderer* renderer, TTF_Font* font) {
    SDL_Color antique = { 245, 222, 179, 255 };
    SDL_Color red = { 255, 0, 0, 255 };
    int startX = canvasWidth / 2 - tileWidth * 2;
    int currentY = canvasHeight / 2 - tileWidth * 2;
    int gap = fontSize * 2;

    drawSprite(renderer, SpriteName::OuterBackground, 0, 0, canvasWidth, canvasHeight);
    drawText(renderer, font, "YOU DIED", startX, currentY, red); currentY += gap;
    drawText(renderer, font, "HP: " + std::to_string(heroStats.currentHP) + " / " + std::to_string(heroStats.maxHP), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Score: " + std::to_string(heroStats.highscore), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Deaths: " + std::to_string(deathCount), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Killed By: " + heroStats.killedBy, startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Damage Dealt: " + std::to_string(heroStats.damageDealt), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Damage Received: " + std::to_string(heroStats.damageReceived), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "Enemies Killed: " + std::to_string(heroStats.enemiesKilled), startX, currentY, antique); currentY += gap;
    drawText(renderer, font, "To restart, press", startX, currentY, antique);
    drawSprite(renderer, SpriteName::Space,
        startX + fontSize * 10, currentY - fontSize,
        tileWidth * 2, static_cast<int>(tileWidth * 2 / 3.7f));
}

// ── pause screen ─────────────────────────────────────────────────────

void renderPauseScreen(SDL_Renderer* renderer, TTF_Font* font) {
    SDL_Color antique = { 245, 222, 179, 255 };
    int leftRightMargin = static_cast<int>(tileWidth * 0.5f);
    int frameSize = static_cast<int>(tileWidth * 1.1f);
    int framePlusGap = static_cast<int>(frameSize * 1.07f);
    int gapX = static_cast<int>(tileWidth * 0.4f);
    int innerX = leftRightMargin;
    int currentY = leftRightMargin;

    drawSprite(renderer, SpriteName::OuterBackground, 0, 0, gridWidth, gridHeight);
    drawSprite(renderer, SpriteName::Wasd, innerX, currentY, static_cast<int>(frameSize * 1.8f), frameSize);
    drawText(renderer, font, "Control your hero movement with WASD or Arrow keys",
        innerX + static_cast<int>(frameSize * 1.8f) + gapX, currentY + frameSize / 2, antique);

    currentY += framePlusGap;
    drawSprite(renderer, SpriteName::BlackDoor, innerX + frameSize / 2, currentY, frameSize, frameSize);
    drawText(renderer, font, "Reach the black door to win a level. Three levels are a dungeon.",
        innerX + static_cast<int>(frameSize * 1.8f) + gapX, currentY + frameSize / 2, antique);
    drawText(renderer, font, "More dungeons and dungeon selection menu will be added soon...",
        innerX + static_cast<int>(frameSize * 1.8f) + gapX, currentY + frameSize / 2 + fontSize, antique);

    currentY += framePlusGap;
    drawSprite(renderer, SpriteName::OverkillOnLarge, innerX + frameSize / 2, currentY, frameSize, frameSize);
    drawText(renderer, font, "As you kill enemies, you accumulate overkill points.",
        innerX + static_cast<int>(frameSize * 1.8f) + gapX, currentY + static_cast<int>(frameSize * 0.3f), antique);
    drawText(renderer, font, "Press space to activate/deactivate. When active, fights consume",
        innerX + static_cast<int>(frameSize * 1.8f) + gapX, currentY + static_cast<int>(frameSize * 0.3f) + fontSize, antique);
    drawText(renderer, font, "points to deal extra damage to stronger enemies.",
        innerX + static_cast<int>(frameSize * 1.8f) + gapX, currentY + static_cast<int>(frameSize * 0.3f) + fontSize * 2, antique);
}