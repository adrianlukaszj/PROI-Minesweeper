#include <iostream>
#include <vector>
#include "ms_board.h"
#include <gtest/gtest.h>

TEST(boardConstructorTest, defaultConstructor)
{
    Board brd;
    ASSERT_EQ(brd.getWidth(), 9);
    ASSERT_EQ(brd.getHeight(), 9);
}

TEST(boardConstructorTest, validConstructor)
{
    {
        Board brd(9, 12);
        ASSERT_EQ(brd.getWidth(), 9);
        ASSERT_EQ(brd.getHeight(), 12);
    }
    {
        Board brd(24, 9);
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
    Board brd;
    std::vector<std::vector<char>> data = brd.getBoardData();
    // for default constructor there should be 9x9=81 tiles
}