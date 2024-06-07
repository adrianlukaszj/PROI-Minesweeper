#include <iostream>
#include <random>
#include <algorithm>
#include "ms_board.h"

#define EMPTY_TILE '.'
#define MINE_TILE 'X'

int Board::getWidth() const {return width;}
int Board::getHeight() const {return height;}
char** Board::getBoardData() const {return board_data;}

Board::~Board() {
    for (int i = 0; i < height; i++) {
        delete[] board_data[i];
    }
    delete[] board_data;
}

bool Board::isMine(int row, int col) {
    if (!isValidTile(row, col)) throw InvalidCoordinateException("Checked tile is out of bounds.\n");
    if (board_data[row][col] == MINE_TILE) return true;
    return false;
}

bool Board::isValidTile(int row, int col)
{
    bool res = true;
    if (row < 0 || row >= height || col < 0 || col >= width) res = false;
    return res;
}

int Board::countMines()
{
    return mineCount;
}

int Board::countAdjacentMines(int row, int col)
{
    // order of checking directions : NW, W, SW, S, SE, E, NE, N
    if (!isValidTile(row, col)) throw InvalidCoordinateException("Cannot count adjacent mines as tile is out of range.\n");
    int mCounter = 0;
    int xDir[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
    int yDir[8] = {-1, 0, 1, 1, 1, 0, -1, -1};

    for (int idx = 0; idx < 8; idx++) {
            int newRow = row + xDir[idx];
            int newCol = col + yDir[idx];
            if (isValidTile(newRow, newCol) && board_data[newRow][newCol] == MINE_TILE) mCounter++;
    }
    return mCounter;
}

int Board::countAllOfType(char type) const
{
    int counter = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (board_data[i][j] == type) ++counter;
        }
    }
    return counter;
}

void Board::initEmptyTiles(Coord* emptyTiles) {
    int counter = 0;
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            emptyTiles[counter++] = { j, i };
        }
    }
}

void Board::placeMines(int mCount) {
    if (width * height <= mCount) throw TooManyMinesException("Board has to have at least 1 empty tile.");
    clearBoard();

    Coord* emptyTiles = new Coord[width * height];
    initEmptyTiles(emptyTiles); // this will be used to ensure, that no coordinates will be rolled twice.
    int remainingTiles = width * height;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(0, remainingTiles - 1);
    std::shuffle(emptyTiles, width*height + emptyTiles, gen);

    for (int i = 0; i < mCount; ++i) {
        int row = emptyTiles[i].y;
        int col = emptyTiles[i].x;
        placeSingleMine(row, col);
    }

    delete[] emptyTiles;
    mineCount = mCount;
}

void Board::placeSingleMine(int row, int col) {
    if (!isValidTile(row, col)) throw InvalidCoordinateException("Coordinate out of range.\n");
    if (board_data[row][col] == MINE_TILE) return;
    board_data[row][col] = MINE_TILE;
    mineCount++;
}

void Board::clearBoard()
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            board_data[i][j] = EMPTY_TILE;
        }
    }
    mineCount = 0;
}

void Board::clearUpdate()
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (board_data[i][j] != EMPTY_TILE && board_data[i][j] != MINE_TILE) board_data[i][j] = EMPTY_TILE;
        }
    }
}

void Board::updateTile(int row, int col)
{
    if (!isValidTile(row, col)) return;
    int mineCount = countAdjacentMines(row, col);
    if (mineCount == 0 || board_data[row][col] == MINE_TILE) return;
    char countChar = mineCount + '0';
    board_data[row][col] = countChar;
}

void Board::updateBoardInfo()
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            updateTile(i, j);
        }
    }
}

void Board::placeMineUpdate(int row, int col)
{
    if (!isValidTile(row, col) || board_data[row][col] == MINE_TILE) return;
    placeSingleMine(row, col);
    updateBoardInfo();
}

void Board::randomizeBoard(int mCount)
{
    clearBoard();
    placeMines(mCount);
    updateBoardInfo();
    mineCount = mCount;
}

std::ostream& operator<<(std::ostream& os, const Board& brd)
{
    for (int i = 0; i < brd.getHeight(); i++) {
        for (int j = 0; j < brd.getWidth(); j++) {
            os << brd.board_data[i][j] << ' ';
        }
        os << '\n';
    }
    return os;
}

char Board::getTile(int row, int col){
    if (isValidTile(row, col)) return board_data[row][col];
    throw InvalidCoordinateException("Coordinate out of range.");
}

std::ostream& operator<<(std::ostream& os, const Coord& coord)
{
    os << "(" << coord.x << ", " << coord.y << ") ";
    return os;
}

Coord* Board::findAllOfType(char type) const
{
    int counter = 0;
    int amount = countAllOfType(type);
    Coord* typeCoordinates = new Coord[amount];
        for (int i = 0; i < getHeight(); i++) {
            for (int j = 0; j < getWidth(); j++) {
                if (board_data[i][j] == type) {
                    typeCoordinates[counter].y = i;
                    typeCoordinates[counter].x = j;
                    counter++;
                }
            if (counter == amount) return typeCoordinates;
        }
    }
    return typeCoordinates;
}

void Board::printAllOfType(char type) const
{
    if (type == MINE_TILE && mineCount == 0) return;
    Coord* typeCoordinates = findAllOfType(type);
    for (int c = 0; c < countAllOfType(type); c++) {
        std::cout << typeCoordinates[c];
    }
    delete[] typeCoordinates;
    std::cout << '\n';
}

