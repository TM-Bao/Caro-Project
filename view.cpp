#include "view.h"

void DrawChessBoard(int size)
{
    // White background for entire console
    SetColor(15, 0);
    ClearScreen();

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            // Alternate colors for chess pattern
            int bg = ((i + j) % 2 == 0) ? 15 : 7; // white and light gray
            SetColor(bg, 0);
            GotoXY(LEFT + 4 * j, TOP + 2 * i);
            cout << "    ";
            GotoXY(LEFT + 4 * j, TOP + 2 * i + 1);
            cout << "    ";
        }
    }
    SetColor(15, 0);
}
void PrintCell(int i, int j, int player)
{
    int bg = ((i + j) % 2 == 0) ? 15 : 7;

    // Trung tâm ô (ngang giữa 4 ký tự, dọc giữa 2 hàng)
    int cellCenterX = LEFT + 4 * j + 0;
    int cellCenterY = TOP + 2 * i + 1; // hàng trên (2 dòng, 0 và +1)

    if (player == -1)
    {
        SetColor(bg, 12); // Đỏ cho X
        GotoXY(cellCenterX, cellCenterY);
        cout << "X";
    }
    else if (player == 1)
    {
        SetColor(bg, 9); // Xanh cho O
        GotoXY(cellCenterX, cellCenterY);
        cout << "O";
    }

    SetColor(15, 0);
}
void DrawPlayerInfo(bool turn)
{
    int infoX = LEFT + BOARD_SIZE * 4 + 6;
    int infoY = TOP + 1;

    SetColor(15, 0);
    GotoXY(infoX, infoY);
    cout << "==============================";
    GotoXY(infoX, infoY + 1);
    cout << "       THONG TIN NGUOI CHOI";
    GotoXY(infoX, infoY + 2);
    cout << "==============================";

    // X
    GotoXY(infoX, infoY + 4);
    SetColor(12, 0);
    cout << "[X] Nguoi choi X (Do)";
    if (turn)
    {
        SetColor(10, 0);
        cout << "  <-- Dang danh";
    }

    // O
    GotoXY(infoX, infoY + 6);
    SetColor(9, 0);
    cout << "[O] Nguoi choi O (Xanh)";
    if (!turn)
    {
        SetColor(10, 0);
        cout << "  <-- Dang danh";
    }

    SetColor(15, 0);
    GotoXY(0, 0); // Đưa con trỏ về góc
}


