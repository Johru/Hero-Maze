#include "utility.h"
#include "variables.h"
#include "hero.h"
#include "mapgeneration.h"
#include <cstdlib>
#include <unordered_map>

std::vector<std::string> gameLog;

int d6(int numberOfRolls) {
    int total = 0;
    for (int i = 0; i < numberOfRolls; i++)
        total += rand() % 6 + 1;
    return total;
}

int d3(int numberOfRolls) {
    int total = 0;
    for (int i = 0; i < numberOfRolls; i++)
        total += rand() % 3 + 1;
    return total;
}

bool isNotAWall() {
    for (auto& wall : wallPositionList) {
        if (destinationX == wall[0] && destinationY == wall[1])
            return false;
    }
    return true;
}

void battle(Monster& monster) {
    if (heroStats.currentHP < 1 || !monster.alive) return;

    int startingHP = heroStats.currentHP;
    int startingOverkill = heroStats.overKillPoints;
    int damageTracker = 0;
    int roundCount = 0;
    bool overKillUsed = false;
    int xpGain = 0;

    while (monster.HP > 0 && heroStats.currentHP > 0 && roundCount < 10000) {
        int heroAttack = heroStats.SP + d3(1);

        if (heroStats.overKill) {
            heroAttack += heroStats.overKillPoints;
            heroStats.overKill = false;
            overKillUsed = true;
        }

        int monsterAttack = monster.SP + d3(1);
        bool anyDamageDealt = false;

        if (heroAttack > monster.DP) {
            int dmg = heroAttack - monster.DP;
            monster.HP -= dmg;
            damageTracker += dmg;
            anyDamageDealt = true;
        }

        if (monster.HP > 0 && monsterAttack > heroStats.DP) {
            heroStats.currentHP -= monsterAttack - heroStats.DP;
            anyDamageDealt = true;
        }

        if (!anyDamageDealt) {
            break;
        }

        ++roundCount;
    }

    int hpLost = startingHP - heroStats.currentHP;

    if (monster.HP <= 0) {
        monster.alive = false;
        heroStats.enemiesKilled++;

        if (monster.hasKey) {
            heroStats.hasKey = true;
        }

        if (monster.image == SpriteName::Skeleton) xpGain = 1;
        if (monster.image == SpriteName::Boss)     xpGain = 5;
        if (monster.image == SpriteName::Guard)    xpGain = 3;

        if (monster.HP < 0) {
            heroStats.overKillPoints += -monster.HP;
            if (overKillUsed) {
                heroStats.overKillPoints = 0;
            }
        }
    }

    if (heroStats.currentHP > 0) {
        writeGameLog(
            "HP lost " + std::to_string(hpLost) +
            " / Damage given " + std::to_string(damageTracker) +
            " / Overkill points " + std::to_string(heroStats.overKillPoints - startingOverkill)
        );
    }

    heroStats.damageDealt += damageTracker;
    heroStats.damageReceived += hpLost;
    heroStats.currentXP += xpGain;

    static const std::unordered_map<SpriteName, std::string> monsterNames = {
        { SpriteName::Boss,     "Dark Knight" },
        { SpriteName::Skeleton, "Goblin" },
        { SpriteName::Guard,    "Troll" },
    };

    if (heroStats.currentHP < 1) {
        auto it = monsterNames.find(monster.image);
        heroStats.killedBy = (it != monsterNames.end()) ? it->second : "Unknown";
    }

}
    void writeGameLog(const std::string & line) {
        const int logLength = 8;
        gameLog.insert(gameLog.begin(), line);
        if (static_cast<int>(gameLog.size()) > logLength) {
            gameLog.pop_back();
        }
    }