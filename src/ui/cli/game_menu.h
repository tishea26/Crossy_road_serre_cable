
#define NB_OPTIONS 5
#define mod(a, b) (a % b) < 0 ? (a % b) + b : (a % b) //real modulo operator, not remainder as %

//print highlighted option in menu
void print_highlighted_option(WINDOW *win, int op);

//main menu function
int menu(void);