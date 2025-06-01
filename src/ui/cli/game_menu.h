#include <ncurses.h>

/**
 * @file game_menu.h
 * @brief Header file for the CLI Crossy game utils
 * @details This file contains the definition of the game menus
 * @author Mewtella
 * @version 1.0
 */

#define NB_OPTIONS 5
#define NB_OPTIONS_GO 3
#define mod(a, b)                                                              \
    (a % b) < 0 ? (a % b) + b                                                  \
                : (a % b) // real modulo operator, not remainder as %

/**
 * @brief Print highlighted option in the game menu
 * @param win Window of the game menu
 * @param op Selected option
 */
void print_highlighted_option(WINDOW *win, int op);

/**
 * @brief Print highlighted option in the game over menu [DEPRECATED]
 * @param win Window of the game menu
 * @param op Selected option
 */
void print_highlighted_option_go(WINDOW *win, int op);

/**
 * @brief Launch the game menu
 */
int menu(void);

/**
 * @brief Print highlighted option in the game menu [DEPRECATED]
 */
int game_over_menu(void);
