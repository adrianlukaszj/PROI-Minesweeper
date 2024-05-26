#include <iostream>
#include "ms_board.h"

int Board::getWidth() const {return width;}
int Board::getHeight() const {return height;}
char** Board::getBoardData() const {return board_data;}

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

void Board::placeMines(int mines)
{
}

void Board::placeSingleMine(int row, int col) {
    if (row < 0 || row > height - 1 || col < 0 || col > width - 1) throw InvalidCoordinateException("Coordinate out of range.");
    board_data[row][col] = 'X';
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