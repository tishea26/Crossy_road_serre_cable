#include <ncurses.h>

#define NB_OPTIONS 5
#define NB_OPTIONS_GO 3
#define mod(a, b)                                                              \
    (a % b) < 0 ? (a % b) + b                                                  \
                : (a % b) // real modulo operator, not remainder as %

// print highlighted option in menu
void print_highlighted_option(WINDOW *win, int op);

// print highlighted option in game over menu
void print_highlighted_option_go(WINDOW *win, int op);

// main menu function
int menu(void);

// menu when you lose the game
int game_over_menu(void);
