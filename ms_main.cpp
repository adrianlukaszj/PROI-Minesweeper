#include <iostream>
#include "ms_draw.h"

int main()
{
    main_menu();
    return 0;
}
    /*
    Board brd;
    brd.placeMineUpdate(6, 7);
    brd.placeMineUpdate(6, 6);
    std::cout << brd;
    */
   /*
    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality

    init_pair(1, COLOR_BLACK, COLOR_WHITE); // Initialize a color pair
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    int height = 10;
    int width = 10;
    int x = 0, y = 0;

    WINDOW *win = newwin(height+2, width*2+2, 0, 0);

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
        mvchgat(selected, 0, 7, A_REVERSE, 0, NULL);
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
                if(selected == 8) {
                    quit = true;
                } else if(selected == 9) {
                    quit = true;
                }
                break;
        }
    }
    
    endwin();
    return 0;
}

    initscr(); // Initialize the window
    noecho(); // Don't echo any keypresses
    curs_set(FALSE); // Don't display a cursor
    keypad(stdscr, TRUE); // Enable special keys
    start_color(); // Start color functionality

    init_pair(1, COLOR_BLACK, COLOR_WHITE); // Initialize a color pair
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    int height = 10;
    int width = 10;
    int x = 0, y = 0;

    WINDOW *win = newwin(height+2, width*2+2, 0, 0);

    box(win, 0, 0);
    // Print the board
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            if(i == 1 && j == 1) {
                wattron(win, COLOR_PAIR(2)); // Turn on color pair 2
                mvwprintw(win, i+1, j*2+1, "1"); // Print '1' at (i, j)
                wattroff(win, COLOR_PAIR(2)); // Turn off color pair 2
            } else {
                mvwaddch(win, i+1, j*2+1, ACS_DIAMOND); // Print '~' at (i, j)
            }
        }
    }

    wattron(win, COLOR_PAIR(1)); // Turn on color pair 1
    mvwaddch(win, y+1, x*2+1, ACS_DIAMOND); // Print '.' at the current position with color pair 1
    wattroff(win, COLOR_PAIR(1)); // Turn off color pair 1

    int ch;
    while((ch = getch()) != 'q') { // Quit the loop if 'q' is pressed
        mvwaddch(win, y+1, x*2+1, ACS_DIAMOND); // Replace the colored '.' with a normal '.'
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
        }
        wattron(win, COLOR_PAIR(1)); // Turn on color pair 1
        mvwaddch(win, y+1, x*2+1, ACS_DIAMOND); // Print '.' at the new position with color pair 1
        wattroff(win, COLOR_PAIR(1)); // Turn off color pair 1
        wrefresh(win); // Refresh the window

    }

    endwin(); // Clean up and close the window
    
    return 0;
}*/