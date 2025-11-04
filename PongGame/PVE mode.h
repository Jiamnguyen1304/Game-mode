#ifndef PVE_MODE_H
#define PVE_MODE_H
#include "gameplay.h"
#include <vector>
#include "AI.h"
#include <cstdlib>
#include <ctime>

void Easy_mode(std::vector<std::vector<Cell>>& board, int& aiRow, int& aiCol);
void Medium_mode(std::vector<std::vector<Cell>>& board, int& aiRow, int& aiCol);
#endif

