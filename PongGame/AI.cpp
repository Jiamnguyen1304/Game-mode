#include "AI.h"
#include "Gameplay.h"
#include <cstdlib>
#include <algorithm>
using namespace std;



int EvaluatePosition(const vector<vector<Cell>>& board, int row, int col, int player) {
    int score = 0;

    // Prefer center positions
    int centerDist = abs(row - BOARD_SIZE / 2) + abs(col - BOARD_SIZE / 2);
    score += (BOARD_SIZE - centerDist) * 10;

    // Check surrounding pieces
    int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
    int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

    for (int dir = 0; dir < 8; dir++) {
        int ni = row + dx[dir];
        int nj = col + dy[dir];
        if (ni >= 0 && nj >= 0 && ni < BOARD_SIZE && nj < BOARD_SIZE) {
            if (board[ni][nj].c == player) {
                score += 50; // Near friendly piece
            }
            else if (board[ni][nj].c == -player) {
                score += 30; // Near enemy piece (for blocking)
            }
        }
    }

    return score;
}