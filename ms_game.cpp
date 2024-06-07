#include "ms_game.h"

#define HIDDEN_TILE '#'
#define FLAG_TILE 'F'

Game::Game(int height, int width, int minesCount){
    brd = new Board(height, width);
    (*brd).randomizeBoard(minesCount);

    clicksLeft = height*width - minesCount;
    
    screen = new char*[height];
    for (int i = 0; i < height; i++) {
        screen[i] = new char[width];
        for (int j = 0; j < width; j++) {
            screen[i][j] = '#';
        }
    }
}

Game::~Game(){
    for (int i = 0; i < (*brd).getHeight(); i++) {
        delete[] screen[i];
    }
    delete[] screen;
    delete brd;
}

void Game::clickTile(int x, int y){
    if (!(*brd).isValidTile(y, x) || screen[y][x] != HIDDEN_TILE || getGameStatus() != 0)
        return;

    char tile = (*brd).getTile(y, x);
    screen[y][x] = tile;
    clicksLeft--;

    if(tile == EMPTY_TILE){
        clickTile(x-1,y-1);
        clickTile(x-1,y);
        clickTile(x-1,y+1);
        clickTile(x,y-1);
        clickTile(x,y+1);
        clickTile(x+1,y-1);
        clickTile(x+1,y);
        clickTile(x+1,y+1);

    }
    else if(tile == MINE_TILE){
        clicksLeft = -1;
    }
}

void Game::switchFlag(int x, int y){
    if (!(*brd).isValidTile(y, x))
        return;

    if (screen[y][x] == HIDDEN_TILE)
        screen[y][x] = FLAG_TILE;
    else if (screen[y][x] == FLAG_TILE)
        screen[y][x] = HIDDEN_TILE;
}

char Game::getTileChar(int x, int y) const{
    return screen[y][x];
}

void Game::uncoverAllMines(){
    for(int x = 0; x < (*brd).getWidth(); x++){
        for(int y = 0; y < (*brd).getHeight(); y++){
            if ((*brd).getTile(y, x) == MINE_TILE)
                screen[y][x] = MINE_TILE;
        }
    }
}

int Game::flagsLeft(){
    int count = (*brd).countMines();
    for(int x = 0; x < (*brd).getWidth(); x++){
        for(int y = 0; y < (*brd).getHeight(); y++){
            if ((*brd).getTile(y, x) == FLAG_TILE)
                count--;
        }
    }

    return count;
}

// -1 = lost; 0 = ongoing; 1 = won
int Game::getGameStatus() const{
    if (clicksLeft < 0)
        return -1;
    else if (clicksLeft == 0)
        return 1;
    
    return 0;
}