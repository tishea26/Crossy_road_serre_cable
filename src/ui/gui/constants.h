#pragma once

// Window dimension constants
#define WIDTH 1280
#define HEIGHT 900

// Size of the different types of tiles
#define TILE_SIZE 64
#define TILE_OFFSET_X TILE_SIZE / 2
#define TILE_OFFSET_Y TILE_OFFSET_X / 2

// Size of the map
#define WIDTH_TILES WIDTH / TILE_SIZE
#define HEIGTH_TILES HEIGHT / TILE_SIZE * 2


// Animation constants
#define FRAME_BUFFER 3

// Size of the player
#define PLAYER_SIZE_X TILE_SIZE
#define PLAYER_SIZE_Y TILE_SIZE

#define DELAY 1000 / 40 // Delay in milliseconds
#define OBSTACLES_TICK_RATE 5
#define PLAYER_TICK_RATE 3

#define GRASS_TEXTURE 0
#define ROAD_TEXTURE 1
#define WATER_TEXTURE 2
#define STONE_TEXTURE 3
#define CAR_TEXTURE 4
#define TRUCK_TEXTURE 5
#define TURTLE_TEXTURE 6
#define LOG_TEXTURE 7
#define PLAYER_TEXTURE 8

