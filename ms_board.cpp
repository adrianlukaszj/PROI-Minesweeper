#include <iostream>
#include "ms_board.h"

int Board::getWidth() const {return width;}
int Board::getHeight() const {return height;}
char** Board::getBoardData() const {return board_data;}

bool Board::isMine(int row, int col) {
    return 1;
}

void Board::placeMines(int mines)
{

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
void Board::printBoard()
{
    std::cout << this;
}