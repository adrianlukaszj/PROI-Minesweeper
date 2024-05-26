#include <iostream>
#include <vector>

class InvalidDimensionException : public std::runtime_error {
public:
    InvalidDimensionException(const std::string& message)
        : std::runtime_error(message) {}
};

class Board
{
    int width;
    int height;

public:
    std::vector<std::vector<char>> board_data = {};
    Board(int w = 9, int h = 9) : width(w), height(h) {
        if ((width < 9 || width > 30) || (height < 9 || height > 30)) {
            throw InvalidDimensionException("Width / height invalid. Expected dimensions 9-30.");
        }
        // board_data.resize(height, std::vector<char>(width, '.'));
        std::vector<char> row = {};
        for (int j = 1; j <= width; j++) {
                row.push_back('.');
            }
        for (int i = 1; i <= height; i++) {board_data.push_back(row);}
    }

    int getWidth();
    int getHeight();
    std::vector<std::vector<char>> getBoardData();

    bool isMine(int row, int col);
    void placeMines(int mines);

    friend std::ostream& operator<<(std::ostream& os, const Board& brd);
    void printBoard();

};