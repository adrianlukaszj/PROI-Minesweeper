#include "ms_draw.h"
#include <ncurses.h>

void main_menu(){
    
    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality

    init_pair(1, COLOR_BLACK, COLOR_WHITE); // Initialize a color pair
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    int ch;
    bool quit = false;
    int selected = 8;
    while(!quit) {
        clear();

        mvprintw(1, 3, "___  ________ _   _  _____ _____  _    _ _____ ___________ ___________ ");
        mvprintw(2, 3, "|  \\/  |_   _| \\ | ||  ___/  ___|| |  | |  ___|  ___| ___ \\  ___| ___ \\");
        mvprintw(3, 3, "| .  . | | | |  \\| || |__ \\ `--. | |  | | |__ | |__ | |_/ / |__ | |_/ /");
        mvprintw(4, 3, "| |\\/| | | | | . ` ||  __| `--. \\| |/\\| |  __||  __||  __/|  __||    / ");
        mvprintw(5, 3, "| |  | |_| |_| |\\  || |___/\\__/ /\\  /\\  / |___| |___| |   | |___| |\\ \\ ");
        mvprintw(6, 3, "\\_|  |_/\\___/\\_| \\_/\\____/\\____/  \\/  \\/\\____/\\____/\\_|   \\____/\\_| \\_|");

        mvprintw(8, 35, "1. Play");
        mvprintw(9, 35, "2. Quit");
        mvchgat(selected, 35, 7, A_REVERSE, 0, NULL);
        refresh();

        ch = getch();

        switch(ch) {
            case KEY_UP:
                selected = 8;
                break;
            case KEY_DOWN:
                selected = 9;
                break;
            case ' ':
            case '\n':
                quit = true;
                break;
            case 'q':
                endwin();
                return;
        }
    }
    clear();
    endwin();
    if (selected == 8){
        draw_board();
    }
    else if (selected == 9){
        return;
    }
    return;
}

void correct_character(int i, int j, char char_tile, WINDOW *win){
    if (char_tile == '.') {
        mvwaddch(win, i+1, j*2+1, ACS_BULLET);
    }
    else if (char_tile <= '9' && char_tile > '0'){
        wattron(win, COLOR_PAIR(char_tile+1-'0'));
        mvwaddch(win, i+1, j*2+1, char_tile);
        wattroff(win, COLOR_PAIR(char_tile+1-'0'));
    }
    else if (char_tile == 'X'){
        mvwaddch(win, i+1, j*2+1, 'X');
    }
    else{
        wattron(win, COLOR_PAIR(2));
        mvwaddch(win, i+1, j*2+1, ACS_DIAMOND);
        wattroff(win, COLOR_PAIR(2));
    }
}

void draw_board(){
    Board brd(15, 10);
    brd.placeMineUpdate(2, 4);
    brd.placeMineUpdate(5, 7);
    brd.placeMineUpdate(2, 3);
    brd.placeMineUpdate(3, 5);

    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality

    init_pair(1, COLOR_BLACK, COLOR_WHITE); // Initialize a color pair
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_RED, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_YELLOW, COLOR_BLACK);
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(7, COLOR_CYAN, COLOR_BLACK);
    init_pair(8, COLOR_CYAN, COLOR_BLACK);
    init_pair(9, COLOR_CYAN, COLOR_BLACK);
    
    int height = brd.getWidth();
    int width = brd.getHeight();
    int ch;
    int board_x = 3;
    int board_y = 1;

    int x = 0, y = 1;
    mvprintw(0, 0, "Move with arrow keys, press 'q' to quit, press space to select a tile.");


    WINDOW *win = newwin(height+2, width*2+2, board_y, board_x);

    box(win, 0, 0);
    // Print the board
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            char char_tile = brd.getTile(j, i);
            correct_character(i, j, brd.getTile(j, i), win);
        }
    }
    refresh();
    wrefresh(win);
    bool playing = true;

    while((ch = getch()) != 'q' && playing) { // Quit the loop if 'q' is pressed
        correct_character(y, x, brd.getTile(x, y), win); // Replace the colored '.' with a normal '.'
        switch(ch) {
            case KEY_UP:
                if(y > 0) y--;
                break;
            case KEY_DOWN:
                if(y < height-1) y++;
                break;
            case KEY_LEFT:
                if(x > 0) x--;
                break;
            case KEY_RIGHT:
                if(x < width-1) x++;
                break;
            case ' ':
                //dorobić funkcje tutaj
                //brb.something
                brd.getTile(x, y);
                if (brd.getTile(x, y) == 'X'){
                    playing = false;
                    mvprintw(0, 0, "You lost, try again, press any key to start again                                               ");
                }
                for(int i = 0; i < height; i++) {
                    for(int j = 0; j < width; j++) {
                        char char_tile = brd.getTile(j, i);
                        correct_character(i, j, brd.getTile(j, i), win);
                    }
                }
                break;
        }
        wattron(win, COLOR_PAIR(1)); // Turn on color pair 1
        char char_tile = brd.getTile(x, y);
        if (char_tile == '.') {
            mvwaddch(win, y+1, x*2+1, ACS_BULLET);
        }
        else{
            mvwaddch(win, y+1, x*2+1, char_tile);
        }
        wattroff(win, COLOR_PAIR(1)); // Turn off color pair 1
        wrefresh(win); // Refresh the window

    }

    endwin(); // Clean up and close the window
    main_menu();
    return;
}