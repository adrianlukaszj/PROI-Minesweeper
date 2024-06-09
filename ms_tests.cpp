#include <iostream>
#include <random>
#include "ms_board.h"
#include "ms_game.h"
#include <gtest/gtest.h>

#define EMPTY_TILE '.'
#define MINE_TILE 'X'

TEST(boardConstructorTest, defaultConstructor)
{
    Board brd;
    ASSERT_EQ(brd.getWidth(), 9);
    ASSERT_EQ(brd.getHeight(), 9);
}

TEST(boardConstructorTest, validConstructor)
{
    {
        Board brd(12, 9);
        ASSERT_EQ(brd.getWidth(), 9);
        ASSERT_EQ(brd.getHeight(), 12);
    }

    {
        Board brd(9, 24);
        ASSERT_EQ(brd.getWidth(), 24);
        ASSERT_EQ(brd.getHeight(), 9);
    }

    {
        Board brd(30, 30);
        ASSERT_EQ(brd.getWidth(), 30);
        ASSERT_EQ(brd.getHeight(), 30);
    }
}

TEST(boardConstructorTest, invalidConstructor)
{
    {
        EXPECT_THROW(Board brd(8, 8), InvalidDimensionException);
        EXPECT_THROW(Board brd(31, 12), InvalidDimensionException);
        EXPECT_THROW(Board brd(29, 31), InvalidDimensionException);
        EXPECT_THROW(Board brd(0, 1), InvalidDimensionException);
    }
}

TEST(boardConstructorTest, defaultBoardData)
{
    int counter = 0;
    Board brd;
    char** data = brd.getBoardData();
    // for default constructor there should be 9x9=81 tiles
    for (int i = 0; i < brd.getHeight(); i++) {
        for (int j = 0; j < brd.getWidth(); j++) {
            if (data[i][j] == EMPTY_TILE)  counter++;
        }
    }
    ASSERT_EQ(counter, 81);
}

TEST(boardConstructorTest, nondefaultBoardData)
{
    {
    int counter = 0;
    Board brd(30, 30);
    char** data = brd.getBoardData();
    for (int i = 0; i < brd.getHeight(); i++) {
        for (int j = 0; j < brd.getWidth(); j++) {
            if (data[i][j] == EMPTY_TILE)  counter++;
        }
    }
    ASSERT_EQ(counter, 900);
    }

    {
    int counter = 0;
    Board brd(24, 15);
    char** data = brd.getBoardData();
    for (int i = 0; i < brd.getHeight(); i++) {
        for (int j = 0; j < brd.getWidth(); j++) {
            if (data[i][j] == EMPTY_TILE)  counter++;
        }
    }
    ASSERT_EQ(counter, 360);
    }
}

TEST(isMineTest, tileAssertion)
{
    Board brd(28, 12);
    brd.placeSingleMine(2, 11);
    ASSERT_EQ(brd.board_data[2][11], MINE_TILE);
    ASSERT_EQ(brd.isMine(2, 11), true);
    brd.placeSingleMine(27, 11);
    ASSERT_EQ(brd.board_data[27][11], MINE_TILE);
    ASSERT_EQ(brd.isMine(27, 11), true);
    brd.placeSingleMine(22, 5);
    ASSERT_EQ(brd.board_data[22][5], MINE_TILE);
    ASSERT_EQ(brd.isMine(22, 5), true);
    ASSERT_EQ(brd.board_data[22][4], EMPTY_TILE);
    ASSERT_EQ(brd.isMine(22, 4), false);
}

TEST(isMineTest, tileAssertionInvalid)
{
    Board brd(15, 17);
    EXPECT_THROW(brd.placeSingleMine(15, 16), InvalidCoordinateException);
    EXPECT_THROW(brd.placeSingleMine(14, 17), InvalidCoordinateException);
    EXPECT_THROW(brd.placeSingleMine(-1, 14), InvalidCoordinateException);
    EXPECT_THROW(brd.isMine(15, 16), InvalidCoordinateException);
}

TEST(isValidTileTest, test1)
{
    Board brd(16, 29);
    EXPECT_EQ(brd.isValidTile(15, 29), false);
    EXPECT_EQ(brd.isValidTile(15, 28), true);
    EXPECT_EQ(brd.isValidTile(1, 0), true);
    EXPECT_EQ(brd.isValidTile(0, 0), true);
    EXPECT_EQ(brd.isValidTile(-1, 0), false);
}

TEST(countMinesTest, tileAssertion)
{
    Board brd(10, 13);
    brd.placeSingleMine(9, 11);
    brd.placeSingleMine(1, 4);
    brd.placeSingleMine(5, 7);
    ASSERT_EQ(brd.countMines(), 3);
    brd.placeSingleMine(9, 12);
    ASSERT_EQ(brd.countMines(), 4);
    brd.placeSingleMine(1, 4);
    ASSERT_EQ(brd.countMines(), 4);
}

TEST(placeMinesTest, smallAmountOfMines)
{
    {
        Board brd;
        brd.placeMines(4);
        ASSERT_EQ(brd.countMines(), 4);
        brd.placeMines(7); // this also checks if clearBoard() functions properly
        ASSERT_EQ(brd.countMines(), 7);
        brd.placeMines(9);
        ASSERT_EQ(brd.countMines(), 9);
    }
    {
        Board brd(30, 30);
        brd.placeMines(25);
        ASSERT_EQ(brd.countMines(), 25);
    }
}

TEST(placeMinesTest, bigAmountOfMines)
{
    {
        Board brd;
        brd.placeMines(52);
        ASSERT_EQ(brd.countMines(), 52);
        ASSERT_EQ(brd.countAllOfType(MINE_TILE), 52);
    }
    {
        Board brd(30, 30);
        brd.placeMines(856);
        ASSERT_EQ(brd.countMines(), 856);
        ASSERT_EQ(brd.countAllOfType(MINE_TILE), 856);
        brd.placeMines(898);
        ASSERT_EQ(brd.countMines(), 898);
        ASSERT_EQ(brd.countAllOfType(MINE_TILE), 898);
        ASSERT_EQ(brd.countAllOfType(EMPTY_TILE), 2);
    }
}

TEST(countAdjacentMinesTest, tileAssertion)
{
    {
        Board brd;
        brd.placeSingleMine(1, 0); brd.placeSingleMine(0, 1);
        ASSERT_EQ(brd.countAdjacentMines(0, 0), 2);
    }
    {
        Board brd(15, 15);
        brd.placeSingleMine(13, 13);
        brd.placeSingleMine(13, 12);
        brd.placeSingleMine(12, 13);
        brd.placeSingleMine(11, 12);
        brd.placeSingleMine(12, 11);
        brd.placeSingleMine(11, 13);
        brd.placeSingleMine(13, 11);
        brd.placeSingleMine(11, 11);
        ASSERT_EQ(brd.countAdjacentMines(12, 12), 8);
    }
}

TEST(countAdjacentMinesTest, assertionWithBoardClear)
{
    Board brd(15, 15);
    brd.placeSingleMine(13, 13);
    brd.placeSingleMine(13, 12);
    brd.placeSingleMine(12, 13);
    ASSERT_EQ(brd.countAdjacentMines(12, 12), 3);
    brd.clearBoard();
    ASSERT_EQ(brd.countAdjacentMines(12, 12), 0);
}

TEST(countAdjacentMinesTest, placeRandomMine)
{
    Board brd(12, 25);
    brd.placeMines(1);
    Coord* coordinates = brd.findAllOfType(MINE_TILE);
    int bomb_y = coordinates[0].y;
    int bomb_x = coordinates[0].x;
    if (brd.isValidTile(bomb_y, bomb_x - 1)) ASSERT_EQ(brd.countAdjacentMines(bomb_y, bomb_x - 1), 1);
    else if (brd.isValidTile(bomb_y, bomb_x + 1)) ASSERT_EQ(brd.countAdjacentMines(bomb_y, bomb_x + 1), 1);

    delete coordinates;
}

TEST(updateTileTest, tileAssertionClearUpdate)
{
    Board brd(12, 10);
    brd.placeSingleMine(11, 9);
    ASSERT_EQ(brd.isMine(11, 9), true);
    brd.updateTile(11, 9);
    ASSERT_EQ(brd.isMine(11, 9), true);
    brd.updateTile(11, 8);
    ASSERT_EQ(brd.getTile(11, 8), '1'); // from now on I will be using getTile function to get chars on tiles.
    brd.placeSingleMine(11, 7);
    brd.updateTile(11, 8);
    ASSERT_EQ(brd.getTile(11, 8), '2');
    brd.clearUpdate();
    ASSERT_EQ(brd.isMine(11, 9), true);
    ASSERT_EQ(brd.getTile(11, 8), EMPTY_TILE);
}

TEST(placeMineUpdateTest, test1)
{
    Board brd;
    brd.placeMineUpdate(6, 7);
    brd.placeMineUpdate(6, 6);
    ASSERT_EQ(brd.countAdjacentMines(7, 7), 2);
    ASSERT_EQ(brd.getTile(7, 7), '2');
    brd.placeMineUpdate(7, 7);
    ASSERT_EQ(brd.countAdjacentMines(8, 8), 1);
    ASSERT_EQ(brd.getTile(8, 8), '1');
    ASSERT_EQ(brd.getTile(7, 6), '3');
}

TEST(updateBoardInfoTest, tileAssertion)
{
    Board brd(10, 10);
    brd.placeSingleMine(2, 4);
    brd.placeSingleMine(5, 7);
    brd.placeSingleMine(2, 3);
    brd.placeSingleMine(3, 5);
    brd.updateBoardInfo();
}

TEST(updateBoardInfoTest, randMineCoordinateTest)
{
    Board brd(21, 20);
    brd.randomizeBoard(3); // this checks randomizeBoard functionality
    ASSERT_EQ(brd.countMines(), 3);
    Coord* coords = brd.findAllOfType(MINE_TILE);
    for (int i = 0; i < 3; i++) {
        ASSERT_EQ(brd.isMine(coords[i].y, coords[i].x), true); // this checks findAllMines functioniality
    }

    delete coords;
}

TEST(updateBoardInfoTest, placeMinesTest)
{
    Board brd(26, 28);
    brd.placeMines(6);
    brd.updateBoardInfo();
    Coord* coords = brd.findAllOfType(MINE_TILE);
    for (int i = 0; i < 3; i++) {
        ASSERT_EQ(brd.isMine(coords[i].y, coords[i].x), true); // this checks findAllMines functioniality
    }
    brd.clearBoard();
    brd.placeSingleMine(2, 3);
    ASSERT_EQ(brd.getTile(2, 2), EMPTY_TILE);
    brd.updateBoardInfo();
    ASSERT_EQ(brd.getTile(3, 3), '1');

    delete coords;
}

TEST(randomizeBoardTest, test1)
{
    {
        Board brd(23, 17);
        brd.randomizeBoard(5);
        ASSERT_EQ(brd.countAllOfType(MINE_TILE), 5);
        brd.randomizeBoard(91);
        ASSERT_EQ(brd.countAllOfType(MINE_TILE), 91);
        ASSERT_EQ(brd.countMines(), 91);
    }
    {
        Board brd(30, 30);
        brd.randomizeBoard(400);
        ASSERT_EQ(brd.countAllOfType(MINE_TILE), 400);
        ASSERT_EQ(brd.countMines(), 400);
    }
}

TEST(gameTest, gameConstructor){
    Game game(20, 15, 5);

    for(int x = 0; x < 15; x++){
        for(int y = 0; y < 20; y++){
            ASSERT_EQ(game.getTileChar(x, y), '#');
        }
    }

    ASSERT_EQ(game.getGameStatus(), 0);
}

TEST(gameTest, flagSwitch){
    Game game(20, 15, 5);

    game.switchFlag(10, 10);
    game.switchFlag(5, 10);
    game.switchFlag(1, 1);
    ASSERT_EQ(game.getTileChar(10, 10), 'F');
    ASSERT_EQ(game.getTileChar(10, 10), 'F');
    ASSERT_EQ(game.getTileChar(10, 10), 'F');
    game.switchFlag(1, 1);
    ASSERT_EQ(game.getTileChar(1, 1), '#');
}

TEST(gameTest, uncoverMines){
    Game game(30, 30, 14);

    game.uncoverAllMines();
    int count = 0;

    for(int i = 0; i < 30; i++){
        for(int j = 0; j < 30; j++){
            if (game.getTileChar(i, j) == 'X')
                count++;
        }
    }

    ASSERT_EQ(count, 14);
}

TEST(gameTest, uncoverEmptyTiles){
    Game game(30, 30, 0);

    game.clickTile(0, 0);
    int count = 0;

    for(int i = 0; i < 30; i++){
        for(int j = 0; j < 30; j++){
            if (game.getTileChar(i, j) == EMPTY_TILE)
                count++;
        }
    }

    ASSERT_EQ(count, 900);
}

TEST(gameTest, winGame){
    Game game(30, 30, 500);

    game.uncoverAllMines();

    ASSERT_EQ(game.getGameStatus(), 0);

    for(int i = 0; i < 30; i++){
        // Additional check but random, should pass majority of times
        // ASSERT_EQ(game.getGameStatus(), 0);
        for(int j = 0; j < 30; j++){
            if (game.getTileChar(i, j) != 'X')
                game.clickTile(i, j);
        }
    }

    ASSERT_EQ(game.getGameStatus(), 1);
}

TEST(gameTest, looseGame){
    Game game(30, 30, 20);

    ASSERT_EQ(game.getGameStatus(), 0);

    for(int i = 0; i < 30; i++){
        for(int j = 0; j < 30; j++){
            game.clickTile(i, j);
        }
    }

    ASSERT_EQ(game.getGameStatus(), -1);
}

/* int main()
{
    Board brd(10, 10);
    brd.randomizeBoard(6);
    std::cout << brd << '\n';
    brd.printAllOfType(EMPTY_TILE);
} */