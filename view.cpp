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
    int cellCenterX = LEFT + 4 * j + 2;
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
    // Clear the entire line to avoid leftover artifacts
    SetColor(15, 0);
    cout << "                              ";
    GotoXY(infoX, infoY + 4);
    // White background, red text for X label
    SetColor(15, 12);
    cout << "[X] Nguoi choi X (Do)";
    if (turn)
    {
        // White background, green text for active marker
        SetColor(15, 10);
        cout << "  <-- Dang danh";
    }

    // O
    GotoXY(infoX, infoY + 6);
    // Clear the entire line to avoid leftover artifacts
    SetColor(15, 0);
    cout << "                              ";
    GotoXY(infoX, infoY + 6);
    // White background, blue text for O label
    SetColor(15, 9);
    cout << "[O] Nguoi choi O (Xanh)";
    if (!turn)
    {
        // White background, green text for active marker
        SetColor(15, 10);
        cout << "  <-- Dang danh";
    }

    SetColor(15, 0);
    GotoXY(0, 0); // Đưa con trỏ về góc
}


