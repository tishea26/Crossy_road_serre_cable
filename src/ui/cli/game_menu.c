#include <ncurses.h>

#define NB_OPTIONS 5
#define mod(a, b) (a % b) < 0 ? (a % b) + b : (a % b) //real modulo operator, not remainder as %

void print_highlighted_option(WINDOW *win, int op){
	switch (op){
		case 0:
			wattron(win, A_STANDOUT);
			mvwprintw(win, 7, 5, "Solo game");
			wattroff(win, A_STANDOUT);
			mvwprintw(win, 9, 5, "AI play");
			mvwprintw(win, 11, 5, "Themes (coming in later versions)");
			mvwprintw(win, 13, 5, "Settings (coming in later versions)");
			mvwprintw(win, 15, 5, "Quit");
			break;
		case 1:
			mvwprintw(win, 7, 5, "Solo game");
			//highlighted option
			wattron(win, A_STANDOUT);
			mvwprintw(win, 9, 5, "AI play");
			wattroff(win, A_STANDOUT);
			
			mvwprintw(win, 11, 5, "Themes (coming in later versions)");
			mvwprintw(win, 13, 5, "Settings (coming in later versions)");
			mvwprintw(win, 15, 5, "Quit");
			break;
		case 2:
			mvwprintw(win, 7, 5, "Solo game");
			mvwprintw(win, 9, 5, "AI play");
			
			wattron(win, A_STANDOUT);
			mvwprintw(win, 11, 5, "Themes (coming in later versions)");
			wattroff(win, A_STANDOUT);

			mvwprintw(win, 13, 5, "Settings (coming in later versions)");
			mvwprintw(win, 15, 5, "Quit");
			break;
		case 3:
			mvwprintw(win, 7, 5, "Solo game");
			mvwprintw(win, 9, 5, "AI play");
			mvwprintw(win, 11, 5, "Themes (coming in later versions)");

			wattron(win, A_STANDOUT);
			mvwprintw(win, 13, 5, "Settings (coming in later versions)");
			wattroff(win, A_STANDOUT);
			
			mvwprintw(win, 15, 5, "Quit");
			break;
		case 4:
			mvwprintw(win, 7, 5, "Solo game");
			mvwprintw(win, 9, 5, "AI play");
			mvwprintw(win, 11, 5, "Themes (coming in later versions)");
			mvwprintw(win, 13, 5, "Settings (coming in later versions)");
			
			wattron(win, A_STANDOUT);
			mvwprintw(win, 15, 5, "Quit");
			wattroff(win, A_STANDOUT);
			
			break;
	}
}

void launch_option(int op){
	return;
}

int main(void){
    initscr();
	curs_set(0);
	noecho();

	int ymax;
	int xmax;
	getmaxyx(stdscr, ymax, xmax);

	//Initialisation of the box menu
	WINDOW *win = newwin(ymax/2, xmax/2, ymax/4, xmax/4);
	keypad(win, TRUE);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "Blocky Road CLI");

	mvwprintw(win, 2, 2, "Choose your option with the keys");
	//Highlight the current option
	wattron(win, A_STANDOUT);
	mvwprintw(win, 7, 5, "Solo game");
	wattroff(win, A_STANDOUT);
	mvwprintw(win, 9, 5, "AI play");
	mvwprintw(win, 11, 5, "Themes (coming in later versions)");
	mvwprintw(win, 13, 5, "Settings (coming in later versions)");
	mvwprintw(win, 15, 5, "Quit");

	int op = 0; //current option
	int bk = 0; //if we want to break the loop
	int ch;
	while((ch = wgetch(win))){
		switch (ch){
			case KEY_DOWN:
			op = mod((op + 1), NB_OPTIONS);
			print_highlighted_option(win, op);
			continue;

			case KEY_UP:
			op = mod((op - 1), NB_OPTIONS);
			print_highlighted_option(win, op);
			continue;

			case 10: //Enter key
			bk = 1;
			break;

			default:
			continue;
		}

		if (bk){
			break;
		}
	}

	launch_option(op);

    endwin();

    return 0;
}
