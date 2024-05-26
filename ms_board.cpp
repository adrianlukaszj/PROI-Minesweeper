#include <iostream>
#include <vector>
#include "ms_board.h"

int Board::getWidth() {return width;}
int Board::getHeight() {return height;}
std::vector<std::vector<char>> Board::getBoardData() {return board_data;}

bool Board::isMine(int row, int col)
{
    return 1;
}

void Board::placeMines(int mines)
{

}

std::ostream& operator<<(std::ostream& os, const Board& brd)
{
    for (const auto& row : brd.board_data) {
        for (const auto& cell : row) {
            os << cell << ' ';
        }
        os << '\n';
    }
    return os;
}
void Board::printBoard()
{
    std::cout << this;
}