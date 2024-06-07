#pragma once
#include <iostream>
#include <random>

#define EMPTY_TILE '.'
#define MINE_TILE 'X'

class InvalidDimensionException : public std::runtime_error {
public:
    InvalidDimensionException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidCoordinateException : public std::runtime_error {
public:
    InvalidCoordinateException(const std::string& message)
        : std::runtime_error(message) {}
};

class TooManyMinesException : public std::runtime_error {
public:
    TooManyMinesException(const std::string& message)
        : std::runtime_error(message) {}
};

struct Coord {
    int x;
    int y;

    friend std::ostream& operator<<(std::ostream& os, const Coord& brd);
};
class Board
{
    int width;
    int height;
    int mineCount = 0;

    void initEmptyTiles(Coord* emptyTiles); // ONLY FOR EFFICIENCY PURPOSES. used by placeMines function.

public:
    char** board_data;
    Board(int h = 9, int w = 9) : width(w), height(h) {
        if ((width < 9 || width > 30) || (height < 9 || height > 30)) {
            throw InvalidDimensionException("Width / height invalid. Expected dimensions 9-30.");
        }
        // board_data.resize(height, std::vector<char>(width, '.'));
        board_data = new char*[height];
        for (int i = 0; i < height; i++) {
            board_data[i] = new char[width];
            for (int j = 0; j < width; j++) {
                board_data[i][j] = EMPTY_TILE;
            }
        }
    }
    ~Board(); // class Board destructor

    int getWidth() const; // return width of board
    int getHeight() const; // return height of board
    char getTile(int row, int col); // return the char value of an existing tile
    char** getBoardData() const; // return all tiles on board

    int countMines(); // return count of how many mines are on a board
    int countAdjacentMines(int row, int col); // return the count of how many mines are adjacent to a tile
    bool isMine(int row, int col); // return true if tile on (x, y) is a mine
    bool isValidTile(int row, int col); // return if a tile exists on a board

    int countAllOfType(char type) const; // count all tiles that have their char value equal to argument char
    Coord* findAllOfType(char type) const; // find all tiles that have their char value equal to argument char
    void printAllOfType(char type) const; // print coordinates of every tile that has the argument char value

    void placeSingleMine(int row, int col); // place a mine at specified coordinates
    void placeMineUpdate(int row, int col); // place a mine at argument coordinates and update the board
    void placeMines(int mineCount); // place mines randomly using placeSingleMine function (int mines can change according to chosen difficulty)
    void randomizeBoard(int mineCount); // place mines randomly and update the board

    void updateTile(int row, int col); // update a single tile based on the amount of mines adjacent to it
    void updateBoardInfo(); // update tiles based on the amount of mines adjacent to it if current board wasn't updated yet
    void clearBoard(); // empty the board out of all mines or numbers, so that it consists only '.' tiles
    void clearUpdate(); // empty the board out of all numbers, but leave mines where they are.

    friend std::ostream& operator<<(std::ostream& os, const Board& brd); // print out board_data
};