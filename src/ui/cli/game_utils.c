#include "game_utils.h"
#include "game_menu.h"

#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"

#include "../../ai/ai.h"

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

void init_game(CrossyPlayer *player, int width) {
    // Colours initialisation
    start_color();
    init_pair(COLOR_PLAYER, COLOR_GREEN, COLOR_BLACK);
    init_pair(COLOR_OBSTACLE, COLOR_RED, COLOR_BLACK);
    init_pair(COLOR_RIVER, COLOR_CYAN, COLOR_BLUE);
    init_pair(COLOR_ROAD, COLOR_BLACK, COLOR_BLACK);
    init_pair(COLOR_GRASS, COLOR_BLACK, COLOR_GREEN);
    init_pair(COLOR_END, COLOR_MAGENTA, COLOR_BLACK);

    // Player's initial position
    player->current_line     = 0;
    player->current_position = width / 2;
}

void draw_game(CrossyMap *map, CrossyPlayer *player, int height, int width) {
    clear();

    // int window_height = (int)(sizeof(map->lines)/sizeof(int));
    // int window_width = (int)(sizeof(map->lines[0])/sizeof(int));

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // place cursor at position i, j to draw
            move(i, j);

            if (map->lines[i].type == CROSSY_STONE) {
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
                        if (map->lines[i].direction == CROSSY_MOVE_RIGHT) {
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
                        if (map->lines[i].direction == CROSSY_MOVE_LEFT) {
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

            else if ((map->lines[i].type == CROSSY_LOG) ||
                     (map->lines[i].type == CROSSY_TURTLE)) {
                // River zone
                if (map->lines[i].current_state[j]) {
                    if (map->lines[i].current_state[j]) {
                        attron(COLOR_PAIR(COLOR_OBSTACLE));
                        addch('=');
                        attroff(COLOR_PAIR(COLOR_OBSTACLE));
                    } else {
                        attron(COLOR_PAIR(COLOR_OBSTACLE));
                        addch('%');
                        attroff(COLOR_PAIR(COLOR_OBSTACLE));
                    }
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
    move((int)(player->current_line), player->current_position);
    attron(COLOR_PAIR(COLOR_PLAYER));
    addch('@');
    attroff(COLOR_PAIR(COLOR_PLAYER));

    // Show game info
    move(height + 1, 0);
    printw("Score: %d\t", (int)player->score);
    move(height + 2, 0);
    printw("Press Z, Q, S, D or the arrow keys to move.");
    refresh();
}

void game_loop(CrossyMap *map, CrossyPlayer *player, int height, int width) {
    int  game_over = 0;
    int *max_line  = malloc(sizeof(int));
    max_line[0]    = (int)(player->current_line);

    while (!game_over && player->score < WIN_SCORE) {
        draw_game(map, player, height, width);
        int direction = handle_input(map, player, -1, height, width, max_line);

        if (direction == -5) { // special case: out of the map
            game_over = 1;
        } else {
            game_over = handle_collision(map, player, direction);
        }

        crossy_move_obstacles(map,
                              player); // move all the obstacles at every loop
        if ((int)((int)(player->current_line)) > max_line[0]) {
            player->score++;
            max_line[0]++;
        }
    }

    free(max_line);
    if (game_over) {
        game_over_screen(height, width, player->score);
        return;
    }
    win_screen(height, width);
}

void game_loop_ai(CrossyMap *map, CrossyPlayer *player, int height, int width) {
    int  game_over = 0;
    int *max_line  = malloc(sizeof(int));
    max_line[0]    = (int)(player->current_line);

    while (!game_over && player->score < WIN_SCORE) {
        draw_game(map, player, height, width);
        crossy_move_obstacles(map,
                              player); // move all the obstacles at every loop
        int key = 0;
        switch (choose_direction_la(map, player)) {
            case CROSSY_PLAYER_DOWN:
                key = KEY_UP;
                break;

            case CROSSY_PLAYER_UP:
                key = KEY_DOWN;
                break;

            case CROSSY_PLAYER_LEFT:
                key = KEY_RIGHT;
                break;

            case CROSSY_PLAYER_RIGHT:
                key = KEY_LEFT;
                break;

            default:
                break;
        }

        int direction = handle_input(map, player, key, height, width, max_line);

        if (direction == -5) { // special case: out of the map
            game_over = 1;
        } else {
            game_over = handle_collision(map, player, direction);
        }

        if ((int)(player->current_line) > max_line[0]) {
            player->score++;
            max_line[0]++;
        }
    }

    free(max_line);
    if (game_over) {
        game_over_screen(height, width, player->score);
        return;
    }
    win_screen(height, width);
}

int handle_input(CrossyMap *map, CrossyPlayer *player, int arg, int height,
                 int width, int *max_line) {
    int direction = 0;
    int ch        = arg;
    if (arg == -1) {
        ch = getch();
    }
    switch (ch) {
        case 'z':
        case 'Z':
        case KEY_UP:
            if ((int)(player->current_line) == 0) {
                // special case: out of the map, game over
                return -5;
            }
            if ((int)(player->current_line) > 0) {
                player->current_line--;
                direction = -2;
            }
            break;

        case 'q':
        case 'Q':
        case KEY_LEFT:
            if (player->current_position > 0) {
                player->current_position--;
                direction = -1;
            }
            break;

        case 's':
        case 'S':
        case KEY_DOWN:
            if ((int)(player->current_line) == height - 1) {
                crossy_slide_window(map, player);
            }
            if ((int)(player->current_line) < height - 1) {
                player->current_line++;
                direction = 2;
                if ((int)(player->current_line) == height - 1) {
                    crossy_slide_window(map, player);
                    max_line[0]--;
                }
            }
            break;

        case 'd':
        case 'D':
        case KEY_RIGHT:
            if ((int)(player->current_position) < width - 1) {
                player->current_position++;
                direction = 1;
            }
    }

    return direction;
}

int handle_collision(CrossyMap *map, CrossyPlayer *player, int direction) {
    int collision = 0;
    int i         = (int)(player->current_line);
    int j         = player->current_position;

    // out of the map
    if (i < 0) {
        return 1;
    }
    // differenciate the obstacles
    switch (map->lines[i].type) {
        case CROSSY_STONE:
            // illegal move: we go back
            if (map->lines[i].current_state[j]) {
                switch (direction) {
                    case -1:
                        player->current_position++;
                        break;

                    case 1:
                        player->current_position--;
                        break;

                    case -2:
                        player->current_line++;
                        break;

                    case 2:
                        player->current_line--;
                        break;
                }
            }
            break;

        case CROSSY_CAR:
        case CROSSY_TRUCK:
            // game over move, end of the game
            if (map->lines[i].current_state[j]) {
                collision = 1;
            }
            break;

        case CROSSY_LOG:
        case CROSSY_TURTLE:
            // we need to be on the obstacle not to die in the river
            if (!(map->lines[i].current_state[j])) {
                collision = 1;
            }
            break;
    }

    return collision;
}

void game_over_screen(int height, int width, int score) {
    clear();
    mvprintw(height / 2, width / 2 - 17, "Game Over ! Try again next time ;)");
    mvprintw(height / 2 + 1, width / 2 - 9, "Your score was %d", score);
    mvprintw(height / 2 + 2, width / 2 - 13, "Press a key to continue...");
    refresh();
    getch();
}

void win_screen(int height, int width) {
    clear();
    mvprintw(height / 2, width / 2,
             "Congratulations ! You finished the level.");
    mvprintw(height / 2 + 1, width / 2, "Press a key to continue...");
    refresh();
    getch();
}
