# CLI Documentation

## Index
- [CLI Documentation](# -cli-documentation)
- [Index](# -index)
- [Overview](# -overview)
- [Dependencies](# -dependencies)
- [Building](# -building)
- [How it works](# -how-it-works)
- [Credits](# -credits)

## Overview

This document is made to describe the CLI (Command Line Interface) version of the Blocky Road project.

## Dependencies

- ncurses

## Building

Run `make cli` from the root of the project. If you want to run it at the same time, you can use `make run/cli`

If you want to build yourself the project, do not forget the `-lncurses` flag for the compiler to recognise ncurses.

## How it works

The CLI codebase is divided in 3 parts : main.c, game_utils.c (and game_utils.h), game_menu.c (and game_menu.h). Their roles are the following :
- *Main :* This file is what makes the game start, by linking with game_utils and game_menu functions.
- *Game Utils :* This file describes the utilitary functions used throughout the game like `draw_game()` to draw the game assets in the CLI, `handle_input()` to handle user and/or AI input and `game_loop()` to make the game run.
- *Game Menu :* This file describes the functions used to manage game menus. For now, only the main menu is used as a starting menu, proposing options like 'Solo game', 'AI play' or 'Quit'. We have this menu when starting the game, and when finishing our game. (by either losing or winning)

The assets are drawn with ncurses color attributes, and thus require the user's terminal to handle colors. It is not mandatory, but will enhance greatly your game experience.

For now, we cannot leave while being in-game, so you can only use Ctrl+C to quit the window in-game. The best way of quitting the game is losing and select the 'Quit' option in the game menu.


## Credits

This document was written by Salif Véret, responsible for the CLI part of the project, brought to you by the *Serre-Câble* Team.
