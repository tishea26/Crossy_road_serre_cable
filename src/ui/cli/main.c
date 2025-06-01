#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"

#include "game_menu.h"
#include "game_utils.h"

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define HEIGHT 20
#define WIDTH 40

#include "core/core.h"

#ifndef TESTING
#define TESTING

void launch_game(void) {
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
}

int main(void) {
    int op; // launch menu and get chosen option
    int loop = 1;


    while (loop) {
        op = menu();
        switch (op) {
            case 0: // solo game, launch core program
                launch_game();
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
                loop = 0;
                break;

            default:
                break;
        }
        
        usleep(500000);
    }

    return 0;
}

#endif
