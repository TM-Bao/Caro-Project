#ifndef VIEW_H
#define VIEW_H

#include "utils.h"

#define BOARD_SIZE 12
#define LEFT 3
#define TOP 1

void DrawChessBoard(int size);
void PrintCell(int i, int j,int player);
void DrawPlayerInfo(bool turn);

#endif

