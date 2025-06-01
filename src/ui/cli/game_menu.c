#include "game_menu.h"
#include <ncurses.h>

void print_highlighted_option(WINDOW *win, int op) {
    switch (op) {
        case 0:
            wattron(win, A_STANDOUT);
            mvwprintw(win, 7, 5, "Solo game");
            wattroff(win, A_STANDOUT);
            mvwprintw(win, 9, 5, "AI play");
            mvwprintw(win, 11, 5, "Themes (coming in later versions)");
            mvwprintw(win, 13, 5, "Settings (coming in later versions)");
            mvwprintw(win, 15, 5, "Quit");
            break;
        case 1:
            mvwprintw(win, 7, 5, "Solo game");
            // highlighted option
            wattron(win, A_STANDOUT);
            mvwprintw(win, 9, 5, "AI play");
            wattroff(win, A_STANDOUT);

            mvwprintw(win, 11, 5, "Themes (coming in later versions)");
            mvwprintw(win, 13, 5, "Settings (coming in later versions)");
            mvwprintw(win, 15, 5, "Quit");
            break;
        case 2:
            mvwprintw(win, 7, 5, "Solo game");
            mvwprintw(win, 9, 5, "AI play");

            wattron(win, A_STANDOUT);
            mvwprintw(win, 11, 5, "Themes (coming in later versions)");
            wattroff(win, A_STANDOUT);

            mvwprintw(win, 13, 5, "Settings (coming in later versions)");
            mvwprintw(win, 15, 5, "Quit");
            break;
        case 3:
            mvwprintw(win, 7, 5, "Solo game");
            mvwprintw(win, 9, 5, "AI play");
            mvwprintw(win, 11, 5, "Themes (coming in later versions)");

            wattron(win, A_STANDOUT);
            mvwprintw(win, 13, 5, "Settings (coming in later versions)");
            wattroff(win, A_STANDOUT);

            mvwprintw(win, 15, 5, "Quit");
            break;
        case 4:
            mvwprintw(win, 7, 5, "Solo game");
            mvwprintw(win, 9, 5, "AI play");
            mvwprintw(win, 11, 5, "Themes (coming in later versions)");
            mvwprintw(win, 13, 5, "Settings (coming in later versions)");

            wattron(win, A_STANDOUT);
            mvwprintw(win, 15, 5, "Quit");
            wattroff(win, A_STANDOUT);

            break;
    }
}

void print_highlighted_option_go(WINDOW *win, int op) {
    switch (op) {
        case 0:
            wattron(win, A_STANDOUT);
            mvwprintw(win, 7, 5, "Restart");
            wattroff(win, A_STANDOUT);
            mvwprintw(win, 9, 5, "Starting menu");
            mvwprintw(win, 11, 5, "Quit");
            break;

        case 1:
            mvwprintw(win, 7, 5, "Restart");
            // highlighted option
            wattron(win, A_STANDOUT);
            mvwprintw(win, 9, 5, "Starting menu");
            wattroff(win, A_STANDOUT);

            mvwprintw(win, 11, 5, "Quit");
            break;

        case 2:
            mvwprintw(win, 7, 5, "Restart");
            mvwprintw(win, 9, 5, "Starting menu");

            wattron(win, A_STANDOUT);
            mvwprintw(win, 11, 5, "Quit");
            wattroff(win, A_STANDOUT);

            break;

        default:
            break;
    }
}

int menu(void) {
    initscr();
    curs_set(0);
    noecho();

    int ymax;
    int xmax;
    getmaxyx(stdscr, ymax, xmax);

    // Initialisation of the box menu
    WINDOW *win = newwin(ymax / 2, xmax / 2, ymax / 4, xmax / 4);
    keypad(win, TRUE);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, "Blocky Road CLI");

    mvwprintw(win, 2, 2, "Choose your option with the keys");
    // Highlight the current option
    wattron(win, A_STANDOUT);
    mvwprintw(win, 7, 5, "Solo game");
    wattroff(win, A_STANDOUT);
    mvwprintw(win, 9, 5, "AI play");
    mvwprintw(win, 11, 5, "Themes (coming in later versions)");
    mvwprintw(win, 13, 5, "Settings (coming in later versions)");
    mvwprintw(win, 15, 5, "Quit");

    int op = 0; // current option
    int bk = 0; // if we want to break the loop
    int ch;
    while ((ch = wgetch(win))) {
        switch (ch) {
            case KEY_DOWN:
                op = mod((op + 1), NB_OPTIONS);
                print_highlighted_option(win, op);
                continue;

            case KEY_UP:
                op = mod((op - 1), NB_OPTIONS);
                print_highlighted_option(win, op);
                continue;

            case 10: // Enter key
                bk = 1;
                break;

            default:
                continue;
        }

        if (bk) {
            break;
        }
    }

    endwin();

    return op;
}

int game_over_menu(void) {
    initscr();
    curs_set(0);
    noecho();

    int ymax;
    int xmax;
    getmaxyx(stdscr, ymax, xmax);

    // Initialisation of the box menu
    WINDOW *win = newwin(ymax / 2, xmax / 2, ymax / 8, xmax / 4);
    keypad(win, TRUE);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, "Blocky Road CLI");

    mvwprintw(win, 1, 2, "You lost ! Skill issue haha");
    mvwprintw(win, 2, 2, "Choose your option with the keys");
    // Highlight the current option
    wattron(win, A_STANDOUT);
    mvwprintw(win, 7, 5, "Restart");
    wattroff(win, A_STANDOUT);
    mvwprintw(win, 9, 5, "Starting menu");
    mvwprintw(win, 11, 5, "Quit");

    int op = 0; // current option
    int bk = 0; // if we want to break the loop
    int ch;
    while ((ch = wgetch(win))) {
        switch (ch) {
            case KEY_DOWN:
                op = mod((op + 1), NB_OPTIONS_GO);
                print_highlighted_option_go(win, op);
                continue;

            case KEY_UP:
                op = mod((op - 1), NB_OPTIONS_GO);
                print_highlighted_option_go(win, op);
                continue;

            case 10: // Enter key
                bk = 1;
                break;

            default:
                continue;
        }

        if (bk) {
            break;
        }
    }

    endwin();

    return op;
}
