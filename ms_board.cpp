#include <iostream>
#include <random>
#include "ms_board.h"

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
    if (board_data[row][col] == 'X') return 1;
    return 0;
}

int Board::countMines()
{
    int counter = 0;
    for (int i = 0; i < getHeight(); i++) {
        for (int j = 0; j < getWidth(); j++) {
            if (board_data[i][j] == 'X') counter++;
        }
    }
    return counter;
}

int Board::countAdjacentMines(int row, int col)
{
    return 0;
}

void Board::placeMines(int mineCount)
{
    clearBoard(); // first clear the board in order to set-up new mines
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> wDistr(0, width - 1);
    std::uniform_int_distribution<> hDistr(0, height - 1);
    for (int i = 0; i < mineCount; i++) {
        bool minePlaced = 0;
        while (minePlaced != 1) {
            int randomCol = wDistr(gen);
            int randomRow = hDistr(gen);
            if (board_data[randomRow][randomCol] == '.') {
                placeSingleMine(randomRow, randomCol);
                minePlaced = 1;
            }
        }
    }
}

void Board::placeSingleMine(int row, int col) {
    if (row < 0 || row > height - 1 || col < 0 || col > width - 1) throw InvalidCoordinateException("Coordinate out of range.");
    board_data[row][col] = 'X';
}

void Board::clearBoard()
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            board_data[i][j] = '.';
        }
    }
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