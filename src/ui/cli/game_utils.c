#include "game_utils.h"
#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

void init_game(CrossyPlayer *player) {
    // Colours initialisation
    start_color();
    init_pair(COLOR_PLAYER, COLOR_GREEN, COLOR_BLACK);
    init_pair(COLOR_OBSTACLE, COLOR_RED, COLOR_BLACK);
    init_pair(COLOR_RIVER, COLOR_CYAN, COLOR_BLUE);
    init_pair(COLOR_ROAD, COLOR_BLACK, COLOR_BLACK);
    init_pair(COLOR_GRASS, COLOR_BLACK, COLOR_GREEN);
    init_pair(COLOR_END, COLOR_MAGENTA, COLOR_BLACK);

    // Player's initial position
    player->current_line     = HEIGHT - 2;
    player->current_position = WIDTH / 2;
}

void draw_game(CrossyMap *map, CrossyPlayer *player) {
    clear();

    // int window_height = (int)(sizeof(map->lines)/sizeof(int));
    // int window_width = (int)(sizeof(map->lines[0])/sizeof(int));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // place cursor at position i, j to draw
            move(i, j);

            if ((map->lines[i].type == CROSSY_STONE) ||
                (map->lines[i].type == CROSSY_TURTLE)) {
                // Grass zone
                if (map->lines[i].current_state[j]) {
                    // There's the obstacle
                    attron(COLOR_PAIR(COLOR_OBSTACLE));
                    addch('o');
                    attroff(COLOR_PAIR(COLOR_OBSTACLE));
                }

                else {
                    attron(COLOR_PAIR(COLOR_GRASS));
                    addch(' ');
                    attroff(COLOR_PAIR(COLOR_GRASS));
                }
            }

            else if (map->lines[i].type == CROSSY_CAR ||
                     map->lines[i].type == CROSSY_TRUCK) {
                // Road zone
                if (map->lines[i].current_state[j]) {
                    // There's the obstacle
                    if (map->lines[i].type == CROSSY_CAR) {
                        // We want to show the direction of the car
                        if (crossy_type_to_obstacle(map->lines[i].type)
                                .direction == CROSSY_MOVE_RIGHT) {
                            attron(COLOR_PAIR(COLOR_OBSTACLE));
                            addch('>');
                            attroff(COLOR_PAIR(COLOR_OBSTACLE));
                        } else {
                            attron(COLOR_PAIR(COLOR_OBSTACLE));
                            addch('<');
                            attroff(COLOR_PAIR(COLOR_OBSTACLE));
                        }
                    }

                    else {
                        if (crossy_type_to_obstacle(map->lines[i].type)
                                .direction == CROSSY_MOVE_LEFT) {
                            attron(COLOR_PAIR(COLOR_OBSTACLE));
                            addch('}');
                            attroff(COLOR_PAIR(COLOR_OBSTACLE));
                        } else {
                            attron(COLOR_PAIR(COLOR_OBSTACLE));
                            addch('{');
                            attroff(COLOR_PAIR(COLOR_OBSTACLE));
                        }
                    }
                }

                else {
                    attron(COLOR_PAIR(COLOR_ROAD));
                    addch(' ');
                    attroff(COLOR_PAIR(COLOR_ROAD));
                }
            }

            else if (map->lines[i].type == CROSSY_LOG) {
                // River zone
                if (map->lines[i].current_state[j]) {
                    attron(COLOR_PAIR(COLOR_OBSTACLE));
                    addch('=');
                    attroff(COLOR_PAIR(COLOR_OBSTACLE));
                }

                else {
                    attron(COLOR_PAIR(COLOR_RIVER));
                    addch('~');
                    attroff(COLOR_PAIR(COLOR_RIVER));
                }
            }
        }
    }

    // Draw the player
    move(player->current_line, player->current_position);
    attron(COLOR_PAIR(COLOR_PLAYER));
    addch('@');
    attroff(COLOR_PAIR(COLOR_PLAYER));

    // Show game info
    move(HEIGHT + 1, 0);
    printw("Score: %d", (int)player->score);
    move(HEIGHT + 2, 0);
    printw("Press Z, Q, S, D or the arrow keys to move, q to quit.");
    refresh();
}

void game_loop(CrossyMap *map, CrossyPlayer *player) {
    int game_over = 0;
    while (!game_over || player->score < WIN_SCORE) {
        draw_game(map, player);
        handle_input(map, player);

        game_over = crossy_colliding(map, player);
    }
    if (game_over){
        game_over_screen();
        return;
    }
    win_screen();
}

void handle_input(CrossyMap *map, CrossyPlayer *player) {
    int ch = getch();
    switch (ch) {
        case 'z':
        case 'Z':
        case KEY_UP:
            if (player->current_line == 0){
                //we generate new lines if we're already at the top
                crossy_slide_window(map);
                player->current_line--;
            }
            if (player->current_line > 0) {
                player->current_line--;
                if (player->current_line == 0) {
                    crossy_slide_window(map);
                }
            }
            break;

        case 'q':
        case 'Q':
        case KEY_LEFT:
            if (player->current_position > 0) {
                player->current_position--;
            }
            break;

        case 's':
        case 'S':
        case KEY_DOWN:
            if (player->current_line < HEIGHT - 2) {
                player->current_line++;
            }
            break;

        case 'd':
        case 'D':
        case KEY_RIGHT:
            if (player->current_position < WIDTH - 1) {
                player->current_position++;
            }
    }
}

void game_over_screen(void) {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2, "Game Over ! Try again next time ;)");
    mvprintw(HEIGHT / 2, WIDTH / 2, "Press a key to continue...");
    refresh();
    getch();
}

void win_screen(void) {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2,
             "Congratulations ! You finished the level.");
    mvprintw(HEIGHT / 2, WIDTH / 2, "Press a key to continue...");
    refresh();
    getch();
}
