#pragma once
#include <string>
#include <vector>
#include "classes.h"

extern std::vector<std::string> gameLog;

int  d6(int numberOfRolls);
int  d3(int numberOfRolls);
bool isNotAWall();
void battle(Monster& monster);
void writeGameLog(const std::string& line);