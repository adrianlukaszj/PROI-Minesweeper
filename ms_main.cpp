#include <iostream>
#include "ms_board.h"

int main()
{
    Board brd;
    brd.placeMineUpdate(6, 7);
    brd.placeMineUpdate(6, 6);
    std::cout << brd;
}
