#include "ms_board.h"

#define HIDDEN_TILE '#'
#define FLAG_TILE 'F'

class Game{
    Board* brd;
    int clicksLeft;
    char** screen;
public:
    Game(int height, int width, int minesCount);
    ~Game();
    void clickTile(int x, int y);
    void switchFlag(int x, int y);
    char getTileChar(int x, int y) const;
    void uncoverAllMines();
    int flagsLeft();
    int getGameStatus() const;
};