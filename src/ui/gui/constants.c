#include "constants.h"

// Window dimension constants
const int WIDTH         = 1280;
const int HEIGHT        = 900;

// Size of the different types of tiles
const int TILE_SIZE     = 50;
const int TILE_OFFSET_X = TILE_SIZE / 2;
const int TILE_OFFSET_Y = TILE_OFFSET_X / 2;

// Size of the map
const int WIDTH_TILES  = WIDTH / TILE_SIZE;
const int HEIGTH_TILES = HEIGHT / TILE_SIZE * 2;

// Size of the player
const int PLAYER_SIZE_X = TILE_SIZE;
const int PLAYER_SIZE_Y = TILE_SIZE;

const int DELAY     = 1000/40; // Delay in milliseconds
const int OBSTACLES_TICK_RATE = 5;
const int PLAYER_TICK_RATE = 3;

const int GRASS_TEXTURE  = 0;
const int ROAD_TEXTURE   = 1;
const int WATER_TEXTURE  = 2;
const int STONE_TEXTURE  = 3;
const int CAR_TEXTURE    = 4;
const int TRUCK_TEXTURE  = 5;
const int TURTLE_TEXTURE = 6;
const int LOG_TEXTURE    = 7;
const int PLAYER_TEXTURE = 8;
