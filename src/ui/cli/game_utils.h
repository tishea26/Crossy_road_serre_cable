#include <stdlib.h>
#include <ncurses.h>
#include <stdio.h>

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

/*
BASE FUNCTIONS - For the game to work
*/

/**
 * @brief Initialisation of the game
 * @param None
 */
void init_game(void);

/**
 * @brief Start of the game loop
 * @param None
 */
void game_loop(void);

/**
 * @brief Game Over screen when all the lives are consumed
 * @param None
 */
void game_over_screen(void);

/**
 * @brief Win screen when we finish the map (ending map mode, not infinite)
 * @param None
 */
void win_screen(void);

/**
 * @brief Input handling
 * @param None
 */
void handle_input(void);


/*
MISCELLANEOUS - Optional or less important functions, for later
*/

#endif