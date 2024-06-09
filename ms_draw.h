#include <iostream>
#include <ncurses.h>
#include <cstring>
#include <chrono>
#include "ms_game.h"

// function drawing the main menu
void mainMenu();

// function drawing the difficulty menu
void difficultyMenu();

// function drawing the custom menu
void customMenu();

// function drawing the game
void drawGame(int height, int width, int minesCount);