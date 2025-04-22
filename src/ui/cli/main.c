#include <stdio.h>
#include <ncurses.h>
#include "game_utils.h"

#include "core/core.h"

#ifndef TESTING
int main(int argc, char const *argv[]) {

    printf("Welcome to the Crossy CLI\n");
    initscr();
    printw("Hello World !");
    refresh();
    getch();
    endwin();
    return 0;
}
#endif
