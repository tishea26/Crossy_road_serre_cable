#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/next.h"
#include "../../core/player.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @file game_utils.h
 * @brief Header file for the CLI Crossy game utils
 * @details This file contains the definition of all the utility functions
 *          for the CLI Crossy game. The functions are in 2 separate
 *          categories : BASE and MISCELLANEOUS.
 * @author Mewtella
 * @version 1.0
 */

#ifndef GAME_UTILS_H
#define GAME_UTILS_H

#define HEIGHT 20
#define WIDTH 40
#define WIN_SCORE 1000
#define MV_TIMEOUT 5

#define COLOR_PLAYER 0
#define COLOR_OBSTACLE 1
#define COLOR_GRASS 2
#define COLOR_ROAD 3
#define COLOR_RIVER 4
#define COLOR_END 5

/*
BASE FUNCTIONS - For the game to work
*/

/**
 * @brief Initialisation of the game / Game Menu.
 * @param player player of the game
 */
void init_game(CrossyPlayer *player, int width);

/**
 * @brief Drawing of the game (map, player) in ncurses window.A_ALTCHARSET
 * @param map The map of the game
 * @param player The player of the game
 */
void draw_game(CrossyMap *map, CrossyPlayer *player, int height, int width);

/**
 * @brief Start of the game loop
 * @param map The map of the game
 * @param player The player of the game
 * @param height Height of game window
 * @param width Width of game window
 */
void game_loop(CrossyMap *map, CrossyPlayer *player, int height, int width);

/**
 * @brief Start of the game loop for an AI
 * @param map The map of the game
 * @param player The player of the game
 * @param height Height of game window
 * @param width Width of game window
 */
void game_loop_ai(CrossyMap *map, CrossyPlayer *player, int height, int width);

/**
 * @brief Input handling
 * @param player player of the game
 * @param map map of the game
 * @param arg optional, to infer input to the function, if -1 then handle_input
 * takes the user input
 * @param height height of the game window
 * @param width width of the game window
 * @param max_line number of the furthest line reached yet
 * @return the direction in which the player moved: see in handle_input params
 */
int handle_input(CrossyMap *map, CrossyPlayer *player, int arg, int height,
                 int width, int *max_line);

/**
 * @brief Collisions handling, returns 0 if in a no-collision state, -1 if move
 * impossible (ex: moving on a stone), 1 if game over move (ex: moving on a car)
 * @param player player of the game
 * @param map map of the game
 * @param direction direction of the player to do the move, 1 for right, -1 for
 * left, -2 for up, 2 for dpwn, 0 for no move
 */
int handle_collision(CrossyMap *map, CrossyPlayer *player, int direction);

/*
MISCELLANEOUS - Optional or less important functions, for later
*/

/**
 * @brief Game Over screen when all the lives are consumed
 * @param height height of the game window
 * @param width width of the game window
 * @param score score of the player
 */
void game_over_screen(int height, int width, int score);

/**
 * @brief Win screen when we finish the map (ending map mode, not infinite)
 * @param height height of the game window
 * @param width width of the game window
 */
void win_screen(int height, int width);

#endif
