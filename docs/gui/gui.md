# 🖌️ GUI Documentation

## 🗂️ Index

- [🖌️ GUI Documentation](#️-gui-documentation)
  - [🗂️ Index](#️-index)
  - [🪟 Overview](#-overview)
  - [💉 Dependencies](#-dependencies)
  - [🏗️ Building](#️-building)
  - [🛠️ How it works](#️-how-it-works)
  - [🔢 Constants](#-constants)
  - [💠 Ui states](#-ui-states)


## 🪟 Overview

This document is made to describe the GUI (SDL) of the project.

## 💉 Dependencies
- SDL2
- SDL2_image
- SDL2_ttf
- SDL2_mixer

## 🏗️ Building

First, go to the root of the project and run:
```
make gui
```

This will compile the GUI only.


## 🛠️ How it works

The GUI part if built with SDL2 to handle the graphics part of the project. It uses the `core` part to handle the game logic and the map.

The game map is rendered in an isometric view, built with calculations based on constants defined in `ui/gui/constants.h`.

The tiles were designed in Photopea, and the result were stored in `assets/ground` and `assets/obstacles` folders.

## 🔢 Constants

The constants used in the GUI are defined in `ui/gui/constants.h`. They are most of the time dependant on each other in order to keep a cohesive look and an easy way to change the size of the game.

The constants are :

- **WIDTH** (the width of the window)
- **HEIGHT** (the height of the window)

- **TILE_SIZE** (the size of a squared tile)
- **TILE_OFFSET_X** (the offset of a tile on the X axis, used for the isometric view rendering)
- **TILE_OFFSET_Y** (the offset of a tile on the Y axis, used for the isometric view rendering)

- **WIDTH_TILES** (the number of tiles on the X axis)
- **HEIGTH_TILES** (the number of tiles on the Y axis)

- **FRAME_BUFFER** (the size of the frame buffer used to interpolate the player's moves)

- **PLAYER_SIZE_X** (the width of the player)
- **PLAYER_SIZE_Y** (the height of the player)

- **DELAY** (used to control the frame rate of the game)
- **OBSTACLES_TICK_RATE** (the rate at which the obstacles are updated)
- **PLAYER_TICK_RATE** (the rate at which the player is updated)

And then we have the textured used in the game to reference them easily in the code:
- **GRASS_TEXTURE**
- **ROAD_TEXTURE**
- **WATER_TEXTURE**
- **STONE_TEXTURE**
- **CAR_TEXTURE**
- **TRUCK_TEXTURE**
- **TURTLE_TEXTURE**
- **LOG_TEXTURE**
- **PLAYER_TEXTURE**

## 💠 Ui states

Three UI states have been made to handle the different states of the game:
- `Title Screen Mode` : Used to display the title screen of the game
- `Game Mode (Player)` : Used to display the game itself for the player to play
- `Game Mode (AI)` : Used to display the game itself for the AI to play
- `Quit Mode` : Used to quit the game

Those three states have their own integer value to switch between them :
- `Title Screen Mode` : `0`
- `Game Mode (Player)` : `1`
- `Game Mode (AI)` : `2`
- `Quit Mode` : `3`