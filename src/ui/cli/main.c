#include "game_utils.h"
#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"
#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>

#define HEIGHT 20
#define WIDTH 40

#ifndef TESTING
#define TESTING

int main(void) {
    CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
    CrossyPlayer *player = crossy_create_player(map);

    initscr();
    keypad(stdscr, TRUE);
    curs_set(0);
    mvprintw(HEIGHT/2, WIDTH/2, "oui");


    game_loop();

    refresh();
    getch();
    endwin();

    crossy_destroy_map(map);
    crossy_destroy_player(player);
    return 0;
}

#endif
