#include <iostream>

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

class Board
{
    int width;
    int height;

public:
    char** board_data;
    Board(int h = 9, int w = 9) : width(w), height(h) {
        if ((width < 9 || width > 30) || (height < 9 || height > 30)) {
            throw InvalidDimensionException("Width / height invalid. Expected dimensions 9-30.");
        }
        // board_data.resize(height, std::vector<char>(width, '.'));
        board_data = new char*[height + 1];
        for (int i = 0; i <= height; i++) {
            board_data[i] = new char[width + 1];
            for (int j = 0; j <= width; j++) {
                board_data[i][j] = '.';
            }
        }
    }

    int getWidth() const;
    int getHeight() const;
    char** getBoardData() const;

    int countMines();
    bool isMine(int row, int col);

    void placeSingleMine(int row, int col);
    void placeMines(int mines);

    friend std::ostream& operator<<(std::ostream& os, const Board& brd);
};