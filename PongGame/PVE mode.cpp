#include "PVE mode.h"
#include "gameplay.h"
#include "AI.h"
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// Random move function for Easy mode
void Easy_mode(vector<vector<Cell>>& board, int& aiRow, int& aiCol) 
{
	vector<pair<int, int>> nearMoves;   // The empty cells near player's pieces
	vector<pair<int, int>> emptyCells;  // All empty cells

    for (int i = 0; i < BOARD_SIZE; i++) 
    {
        for (int j = 0; j < BOARD_SIZE; j++) 
        {
            if (board[i][j].c == 0) // Empty cell
            { 
                emptyCells.push_back({ i, j });

				// Check if near any player piece
                bool nearPlayer = false;
                for (int dx = -1; dx <= 1; dx++) 
                {
                    for (int dy = -1; dy <= 1; dy++) 
                    {
                        int ni = i + dx, nj = j + dy;
                        if (ni >= 0 && nj >= 0 && ni < BOARD_SIZE && nj < BOARD_SIZE) 
                        {
							if (board[ni][nj].c == -1) // -1 represents player's piece
                            { 
                                nearPlayer = true;
                            }
                        }
                    }
                }

                if (nearPlayer)
                    nearMoves.push_back({ i, j });
            }
        }
    }

	// Prioritize near moves if available
    vector<pair<int, int>> candidateMoves;
    if (!nearMoves.empty())
        candidateMoves = nearMoves;
    else
        candidateMoves = emptyCells;

	// Randomly select a move from candidate moves
    srand(time(0));
    int index = rand() % candidateMoves.size();
    aiRow = candidateMoves[index].first;
    aiCol = candidateMoves[index].second;
}
void Medium_mode(vector<vector<Cell>>& board, int& aiRow, int& aiCol) 
{
	int bestScore = -10000;
	aiRow = -1;
	aiCol = -1;

    double mistakeChance = 0.2;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].c != 0) continue;
            int attackscore = EvaluatePosition(board, i, j, 1);
            int defendscore = EvaluatePosition(board, i, j, -1);
            int totalscore = attackscore + (int)(defendscore * 1.4);
            board[i][j].c = 1;
            if (CheckWin(board, i, j)) {
                board[i][j].c = 0;
                aiRow = i;
                aiCol = j;
                return;
            }
            board[i][j].c = 0;
            if (CheckWin(board, i, j)) {
                board[i][j].c = 0;
                totalscore += 10000;
            }
            board[i][j].c = 0;
            if (totalscore > bestScore) {
                bestScore = totalscore;
                aiRow = i;
                aiCol = j;
			}
        }
    }
    if ((rand() / (double)RAND_MAX) < mistakeChance) {
        vector<pair<int, int>> emptyCells;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j].c == 0) {
					emptyCells.push_back({ i, j });
                }
            }
        }
        if (!emptyCells.empty()) {
            int idx = rand() % emptyCells.size();
            aiRow = emptyCells[idx].first;
            aiCol = emptyCells[idx].second;
		}
    }
}