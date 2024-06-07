#include "ms_board.h"
#include "ms_draw.h"

class Game{
    Board* board;
    int clicksLeft;
    char** screen;
public:
    void startGame();
    void clickTile(int x, int y);
    void switchFlag(int x, int y);
    char getTileChar(int x, int y) const;
    int getGameStatus() const;
};