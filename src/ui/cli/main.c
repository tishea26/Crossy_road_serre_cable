#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"
#include "game_utils.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 20
#define WIDTH 40

#include "core/core.h"

#ifndef TESTING
#define TESTING

int main(void) {
    CrossyMap    *map    = crossy_create_map(HEIGHT, WIDTH);
    CrossyPlayer *player = crossy_create_player(map);

    initscr();
    init_game(player);
    keypad(stdscr, TRUE);
    draw_game(map, player);
    game_loop(map, player);

    refresh();
    getch();
    endwin();

    crossy_destroy_map(map);
    crossy_destroy_player(player);
    return 0;
}

#endif
