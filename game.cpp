#include "game.h"
#include <fstream>
#include <conio.h>
#include <cstdlib>

_POINT _A[BOARD_SIZE][BOARD_SIZE];
bool _TURN = true;
int _X, _Y;

void ResetData()
{
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            _A[i][j].x = 4 * j + LEFT + 2;
            _A[i][j].y = 2 * i + TOP + 1;
            _A[i][j].c = EMPTY;
        }
    _TURN = true;
    _X = _A[0][0].x;
    _Y = _A[0][0].y;
}

bool isFull()
{
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (_A[i][j].c == EMPTY)
                return false;
    return true;
}

Player CheckBoard(int pX, int pY)
{
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (_A[i][j].x == pX && _A[i][j].y == pY && _A[i][j].c == EMPTY)
            {
                _A[i][j].c = (_TURN ? X : O);
                PrintCell(i, j, _A[i][j].c);
                return _A[i][j].c;
            }
    return EMPTY;
}

Player TestBoard()
{
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            Player c = _A[i][j].c;
            if (c == EMPTY)
                continue;

            // horizontal
            if (j + 4 < BOARD_SIZE &&
                _A[i][j + 1].c == c && _A[i][j + 2].c == c &&
                _A[i][j + 3].c == c && _A[i][j + 4].c == c)
                return c;

            // vertical
            if (i + 4 < BOARD_SIZE &&
                _A[i + 1][j].c == c && _A[i + 2][j].c == c &&
                _A[i + 3][j].c == c && _A[i + 4][j].c == c)
                return c;

            // diagonal
            if (i + 4 < BOARD_SIZE && j + 4 < BOARD_SIZE &&
                _A[i + 1][j + 1].c == c && _A[i + 2][j + 2].c == c &&
                _A[i + 3][j + 3].c == c && _A[i + 4][j + 4].c == c)
                return c;

            // anti-diagonal
            if (i - 4 >= 0 && j + 4 < BOARD_SIZE &&
                _A[i - 1][j + 1].c == c && _A[i - 2][j + 2].c == c &&
                _A[i - 3][j + 3].c == c && _A[i - 4][j + 4].c == c)
                return c;
        }
    if (isFull())
        return EMPTY;
    return (Player)2; // continue
}

void StartGame()
{
    ResetData();
    DrawChessBoard(BOARD_SIZE);
    DrawPlayerInfo(_TURN);
    GotoXY(_X, _Y);
}

void MoveUp() { if (_Y > _A[0][0].y) _Y -= 2, GotoXY(_X, _Y); }
void MoveDown() { if (_Y < _A[BOARD_SIZE - 1][BOARD_SIZE - 1].y) _Y += 2, GotoXY(_X, _Y); }
void MoveLeft() { if (_X > _A[0][0].x) _X -= 4, GotoXY(_X, _Y); }
void MoveRight() { if (_X < _A[BOARD_SIZE - 1][BOARD_SIZE - 1].x) _X += 4, GotoXY(_X, _Y); }

void SaveGame(const string& filename)
{
    ofstream f(filename);
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
            f << (int)_A[i][j].c << " ";
        f << "\n";
    }
    f << _TURN;
}

void LoadGame(const string& filename)
{
    ifstream f(filename);
    if (!f) return;

    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            int val; f >> val;
            if (val < -1 || val > 1) val = 0;
            _A[i][j].c = (Player)val;
        }
    f >> _TURN;

    DrawChessBoard(BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            PrintCell(i, j, _A[i][j].c);
    DrawPlayerInfo(_TURN);
    GotoXY(_X, _Y);
}

void RunGameLoop()
{
    bool validEnter = true;
    while (true)
    {
        int key = toupper(_getch());
        if (key == 27) break;
        else if (key == 'W') MoveUp();
        else if (key == 'S') MoveDown();
        else if (key == 'A') MoveLeft();
        else if (key == 'D') MoveRight();
        else if (key == 'L') SaveGame("save.txt");
        else if (key == 'T') LoadGame("save.txt");
        else if (key == VK_RETURN)
        {
            Player move = CheckBoard(_X, _Y);
            if (move != EMPTY)
            {
                Player result = TestBoard();
                if (result != (Player)2)
                {
                    GotoXY(0, TOP + BOARD_SIZE * 2 + 3);
                    if (result == X) cout << "Nguoi choi X thang!\n";
                    else if (result == O) cout << "Nguoi choi O thang!\n";
                    else cout << "Hoa!\n";
                    cout << "Nhan Y de choi lai, phim khac de thoat: ";
                    if (toupper(_getch()) == 'Y')
                        StartGame();
                    else break;
                }
                else _TURN = !_TURN;
                DrawPlayerInfo(_TURN);
            }
        }
    }
}
