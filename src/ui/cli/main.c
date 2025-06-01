#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"

#include "game_utils.h"
#include "game_menu.h"

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 20
#define WIDTH 40

#include "core/core.h"

#ifndef TESTING
#define TESTING

int main(void) {
    int op = menu(); //launch menu and get chosen option

    switch(op){
        case 0: //solo game, launch core program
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
        break;

        case 1:
        printf("Coming later !\n");
        break;

        case 2:
        printf("Coming later !\n");
        break;

        case 3:
        printf("Coming later !\n");
        break;

        case 4:
        printf("Thank you for playing !\n");
        break;

        default:
        break;
    }

    return 0;
}

#endif
