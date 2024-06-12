#include "ms_draw.h"

void mainMenu(){
    
    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality
    timeout(-1);

    init_pair(1, COLOR_BLACK, COLOR_WHITE); // Initialize a color pair
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    int ch;
    bool quit = false;
    int selected = 8;

    while(!quit) {
        clear();

        // Print the title
        mvprintw(1, 3, "___  ________ _   _  _____ _____  _    _ _____ ___________ ___________ ");
        mvprintw(2, 3, "|  \\/  |_   _| \\ | ||  ___/  ___|| |  | |  ___|  ___| ___ \\  ___| ___ \\");
        mvprintw(3, 3, "| .  . | | | |  \\| || |__ \\ `--. | |  | | |__ | |__ | |_/ / |__ | |_/ /");
        mvprintw(4, 3, "| |\\/| | | | | . ` ||  __| `--. \\| |/\\| |  __||  __||  __/|  __||    / ");
        mvprintw(5, 3, "| |  | |_| |_| |\\  || |___/\\__/ /\\  /\\  / |___| |___| |   | |___| |\\ \\ ");
        mvprintw(6, 3, "\\_|  |_/\\___/\\_| \\_/\\____/\\____/  \\/  \\/\\____/\\____/\\_|   \\____/\\_| \\_|");

        // Print the menu options
        mvprintw(8, 35, "1. Play");
        mvprintw(9, 35, "2. Quit");

        // Highlight the selected option
        mvchgat(selected, 35, 7, A_REVERSE, 0, NULL);
        refresh();

        // Get the user's input
        ch = getch();
        switch(ch) {
            case 'W':
            case 'w':
            case KEY_UP:
                selected = 8;
                break;
            case 'S':
            case 's':
            case KEY_DOWN:
                selected = 9;
                break;
            case ' ':
            case '\n':
                quit = true;
                break;
            case 'q':
            case 'Q':
                endwin();
                return;
        }
    }
    clear(); // Clear the screen
    endwin(); // Close the window

    // Handle the user's choice
    if (selected == 8){
        difficultyMenu();
    }
    else if (selected == 9){
        return;
    }
    return;
}

void difficultyMenu(){
    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality
    timeout(-1);

    init_pair(1, COLOR_BLACK, COLOR_WHITE); // Initialize a color pair
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    int ch;
    bool quit = false;
    int selected = 8;

    // Menu options
    const char* options[5] = {"1. Easy", "2. Medium", "3. Hard", "4. Custom", "5. Back"};

    while(!quit) {
        clear();

        // Print the title
        mvprintw(1, 3, "___  ________ _   _  _____ _____  _    _ _____ ___________ ___________ ");
        mvprintw(2, 3, "|  \\/  |_   _| \\ | ||  ___/  ___|| |  | |  ___|  ___| ___ \\  ___| ___ \\");
        mvprintw(3, 3, "| .  . | | | |  \\| || |__ \\ `--. | |  | | |__ | |__ | |_/ / |__ | |_/ /");
        mvprintw(4, 3, "| |\\/| | | | | . ` ||  __| `--. \\| |/\\| |  __||  __||  __/|  __||    / ");
        mvprintw(5, 3, "| |  | |_| |_| |\\  || |___/\\__/ /\\  /\\  / |___| |___| |   | |___| |\\ \\ ");
        mvprintw(6, 3, "\\_|  |_/\\___/\\_| \\_/\\____/\\____/  \\/  \\/\\____/\\____/\\_|   \\____/\\_| \\_|");

        // Print the menu options
        mvprintw(8, 35, "%s", options[0]);
        mvprintw(9, 35, "%s", options[1]);
        mvprintw(10, 35, "%s", options[2]);
        mvprintw(11, 35, "%s", options[3]);
        mvprintw(12, 35, "%s", options[4]);

        // Highlight the selected option
        mvchgat(selected, 35, strlen(options[selected-8]), A_REVERSE, 0, NULL);
        refresh();

        // Menage the user's input
        ch = getch();
        switch(ch) {
            case 'W':
            case 'w':
            case KEY_UP:
                if(selected > 8) selected--;
                break;
            case 'S':
            case 's':
            case KEY_DOWN:
                if(selected < 12) selected++;
                break;
            case ' ':
            case '\n':
                quit = true;
                break;
            case 'q':
            case 'Q':
                endwin();
                return;
        } 
    }
    clear();
    endwin();

    // Handle the user's choice
    if (selected == 8){
        drawGame(9, 9, 10);
    }
    else if (selected == 9){
        drawGame(16, 16, 40);
    }
    else if (selected == 10){
        drawGame(16, 30, 99);
    }
    else if (selected == 11){
        customMenu();
    }
    else if (selected == 12){
        mainMenu();
    }
    return;
}

void customMenu() {
    int height, width, minesCount;
    initscr(); // Initialize the window
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    echo(); // Write the user's input to the screen
    curs_set(1); // Make the cursor visible
    timeout(-1);

    char input[6];

    // Get height, width, and number of mines from the user
    mvprintw(1, 1, "Enter the height (9-30): ");
    getnstr(input, 2);
    height = strtol(input, NULL, 10);

    mvprintw(2, 1, "Enter the width: (9-30): ");
    getnstr(input, 2);
    width = strtol(input, NULL, 10);

    mvprintw(3, 1, "Enter the number of mines: ");
    getnstr(input, 3);
    minesCount = strtol(input, NULL, 10);

    // Check if the input is valid
    if (height == 0 || width == 0 || minesCount == 0 || height > 30 || width > 30 || minesCount > height*width || height < 9 || width < 9 || minesCount < 2) {
        if (height == 0 || width == 0 || minesCount == 0)
            mvprintw(5, 1, "Invalid input. Please enter only integers. Press any key to try again. Press 'q' to go back.");
        else if (height > 30 || width > 30 || height < 9 || width < 9)
            mvprintw(5, 1, "Invalid input. Please enter integers within the range. Press any key to try again. Press 'q' to go back.");
        else if (minesCount >= height*width || minesCount < 2)
            mvprintw(5, 1, "Invalid input. Number of mines must be between 2 and (height*width)-1. Press any key to try again. Press 'q' to go back.");
        else
            mvprintw(5, 1, "Invalid input.");
        refresh();
        char key = getch();
        endwin();
        clear();
        // Handle the user's input
        if (key == 'q' || key == 'Q'){
            mainMenu();
            return;
        }else{
            customMenu();
            return;
        }
    }

    curs_set(0); // Make the cursor invisible
    clear(); // Clear the screen
    endwin(); // End the window
    drawGame(height, width, minesCount); // Start the game
    return;
}

// Function to print a colored character
void printColloredChar(int i, int j, char char_tile, WINDOW *win){
    if (char_tile == EMPTY_TILE) {
        mvwaddch(win, i+1, j*2+1, ACS_BULLET);
    }
    else if (char_tile < '9' && char_tile > '0'){
        wattron(win, COLOR_PAIR(char_tile+1-'0'));
        mvwaddch(win, i+1, j*2+1, char_tile);
        wattroff(win, COLOR_PAIR(char_tile+1-'0'));
    }
    else if (char_tile == MINE_TILE){
        wattron(win, COLOR_PAIR(6));
        mvwaddch(win, i+1, j*2+1, MINE_TILE);
        wattroff(win, COLOR_PAIR(6));
    }
    else if (char_tile == FLAG_TILE){
        wattron(win, COLOR_PAIR(5));
        mvwaddch(win, i+1, j*2+1, char_tile);
        wattroff(win, COLOR_PAIR(5));
    }
    else{
        mvwaddch(win, i+1, j*2+1, ACS_DIAMOND);
    }
}

void drawGame(int height, int width, int minesCount){
    // Create a new game
    Game brd(height, width, minesCount);

    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now(); // Setup timer
    timeout(300);

    // Initialize color pairs
    init_pair(1, COLOR_BLACK, COLOR_WHITE);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_RED, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_YELLOW, COLOR_BLACK);
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(7, COLOR_CYAN, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);
    init_pair(9, COLOR_CYAN, COLOR_BLACK);
    init_pair(10, COLOR_GREEN, COLOR_WHITE);
    init_pair(11, COLOR_RED, COLOR_WHITE);
    init_pair(12, COLOR_BLUE, COLOR_WHITE);
    init_pair(13, COLOR_YELLOW, COLOR_WHITE);
    init_pair(14, COLOR_MAGENTA, COLOR_WHITE);
    init_pair(15, COLOR_CYAN, COLOR_WHITE);
    init_pair(16, COLOR_CYAN, COLOR_WHITE);
    init_pair(17, COLOR_CYAN, COLOR_WHITE);
    init_pair(18, COLOR_CYAN, COLOR_WHITE);
    

    int ch;
    // Set the board's position
    int board_x = 2;
    int board_y = 3;

    int x = 0, y = 0;
    mvprintw(0, 0, "Move with arrow keys or wsad, press 'q' to quit, press space or enter to select a tile.");
    mvprintw(1, 0, "Press F to set/remove a flag. Flags/mines left: %d", brd.flagsLeft());
    mvprintw(2, 0, "Elapsed time: 0");

    // Create a window for the board
    WINDOW *win = newwin(height+2, width*2+2, board_y, board_x);

    box(win, 0, 0); // Create a box around the window

    // Print the board
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            char char_tile = brd.getTileChar(j, i);
            printColloredChar(i, j, brd.getTileChar(j, i), win);
        }
    }
    refresh();
    wrefresh(win);
    bool playing = true;

    while((ch = getch()) != 'q' && playing) { // Quit the loop if 'q' is pressed
        printColloredChar(y, x, brd.getTileChar(x, y), win);
        // Handle the user's input
        switch(ch) {
            case 'Q':
                playing = false;
                break;
            case 'w':
            case 'W':
            case KEY_UP:
                if(y > 0) y--;
                break;
            case 's':
            case 'S':
            case KEY_DOWN:
                if(y < height-1) y++;
                break;
            case 'a':
            case 'A':
            case KEY_LEFT:
                if(x > 0) x--;
                break;
            case 'd':
            case 'D':
            case KEY_RIGHT:
                if(x < width-1) x++;
                break;
            // Switch the flag on the selected tile
            case 'f':
            case 'F':
                brd.switchFlag(x, y);
                printColloredChar(y, x, brd.getTileChar(x, y), win);
                mvprintw(1, 0, "Press F to set/remove a flag. Flags/mines left: %d                                       ", brd.flagsLeft());
                break;
            // Click the selected tile
            case '\n':
            case ' ':
                brd.clickTile(x, y);
                if (brd.getTileChar(x, y) == MINE_TILE){
                    playing = false;
                    timeout(-1);
                    mvprintw(0, 0, "You lost, try again, press any key to start again                                                                                 ");
                    mvprintw(1, 0, "                                                                                                                                  ");
                }
                if(brd.getGameStatus() > 0){
                    playing = false;
                    timeout(-1);
                    mvprintw(0, 0, "You won! Press any key to start again                                                                                             ");
                    mvprintw(1, 0, "                                                                                                                                  ");
                    brd.uncoverAllMines();
                }
                if(brd.getGameStatus() < 0){
                    playing = false;
                    timeout(-1);
                    mvprintw(0, 0, "You lost, press any key to start again                                                                                            ");
                    mvprintw(1, 0, "                                                                                                                                  ");
                    brd.uncoverAllMines();
                }
                // Print the entire board to reflect the changes
                for(int i = 0; i < height; i++) {
                    for(int j = 0; j < width; j++) {
                        char char_tile = brd.getTileChar(j, i);
                        printColloredChar(i, j, brd.getTileChar(j, i), win);
                    }
                }
                break;
        }
        
        // Highlight the selected tile and use color for given char
        char char_tile = brd.getTileChar(x, y);
        // Swap EMPTY_TILE with special chararacter
        if (char_tile == EMPTY_TILE) {
            wattron(win, COLOR_PAIR(1));
            mvwaddch(win, y+1, x*2+1, ACS_BULLET);
            wattroff(win, COLOR_PAIR(1));
        }
        // Swap '#' with special chararacter
        else if (char_tile == HIDDEN_TILE){
            wattron(win, COLOR_PAIR(1));
            mvwaddch(win, y+1, x*2+1, ACS_DIAMOND);
            wattroff(win, COLOR_PAIR(1));
        }
        else if (char_tile < '9' && char_tile > '0'){
            wattron(win, COLOR_PAIR(char_tile+9-'0'));
            mvwaddch(win, y+1, x*2+1, char_tile);
            wattroff(win, COLOR_PAIR(char_tile+9-'0'));
        }
        else if (char_tile == MINE_TILE){
            wattron(win, COLOR_PAIR(14));
            mvwaddch(win, y+1, x*2+1, MINE_TILE);
            wattroff(win, COLOR_PAIR(14));
        }
        else if (char_tile == FLAG_TILE){
            wattron(win, COLOR_PAIR(13));
            mvwaddch(win, y+1, x*2+1, char_tile);
            wattroff(win, COLOR_PAIR(13));
        }
        else{
            wattron(win, COLOR_PAIR(1));
            mvwaddch(win, y+1, x*2+1, ACS_DIAMOND);
            wattroff(win, COLOR_PAIR(1));
        }
        // Update timer
        std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
        mvprintw(2, 0, "Elapsed time: %d                  ", int(std::chrono::duration_cast<std::chrono::seconds>(end - begin).count()));
        
        wrefresh(win); // Refresh the window

    }
    
    delwin(win); // Delete the window
    endwin(); // Clean up and close the window
    mainMenu(); // Return to the main menu
    return;
}