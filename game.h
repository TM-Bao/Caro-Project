#ifndef GAME_H
#define GAME_H

#include "view.h"

enum Player { EMPTY = 0, X = -1, O = 1 };

struct _POINT
{
    int x, y;
    Player c;
};

extern _POINT _A[BOARD_SIZE][BOARD_SIZE];
extern bool _TURN;
extern int _X, _Y;

void ResetData();
void StartGame();
Player CheckBoard(int pX, int pY);
Player TestBoard();
bool isFull();
void MoveUp();
void MoveDown();
void MoveLeft();
void MoveRight();
void SaveGame(const string& filename);
void LoadGame(const string& filename);
void RunGameLoop();

#endif

