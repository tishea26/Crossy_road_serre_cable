#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/obstacle.h"
#include "../../core/player.h"
#include <stdio.h>

#if SDL_ROOT_IS_INCLUDED
#include <SDL.h>
#include <SDL_image.h>
#else
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#endif

// Window dimension constants
const int WIDTH         = 1000;
const int HEIGHT        = 1000;
const int TILE_SIZE     = 45;            // Size of each tile in pixels
const int TILE_OFFSET_X = TILE_SIZE / 2; // Offset of each tile in pixels (x)
const int TILE_OFFSET_Y =
    TILE_OFFSET_X / 2; // Offset of each tile in pixels (y)

const int DELAY     = 100; // Delay in milliseconds
const int TICK_RATE = 10;  // Number of ticks per second

const int GRASS_TEXTURE  = 0;
const int ROAD_TEXTURE   = 1;
const int WATER_TEXTURE  = 2;
const int STONE_TEXTURE  = 3;
const int CAR_TEXTURE    = 4;
const int TRUCK_TEXTURE  = 5;
const int TURTLE_TEXTURE = 6;
const int LOG_TEXTURE    = 7;
const int PLAYER_TEXTURE = 8;

#ifndef TESTING

int *get_ground_texture(CrossyObstacleType type, SDL_Renderer *renderer) {
    int number = 0;
    switch (type) {
        case CROSSY_STONE:
            number = GRASS_TEXTURE;
            break;
        case CROSSY_CAR:
            number = ROAD_TEXTURE;
            break;
        case CROSSY_TRUCK:
            number = ROAD_TEXTURE;
            break;
        case CROSSY_LOG:
            number = WATER_TEXTURE;
            break;
        case CROSSY_TURTLE:
            number = WATER_TEXTURE;
            break;
        default:
            break;
    }
    return number;
}

int *get_obstacle_texture(CrossyObstacleType type, SDL_Renderer *renderer) {
    int number = 0;
    switch (type) {
        case CROSSY_CAR:
            number = CAR_TEXTURE;
            break;
        case CROSSY_TRUCK:
            number = TRUCK_TEXTURE;
            break;
        case CROSSY_LOG:
            number = LOG_TEXTURE;
            break;
        case CROSSY_TURTLE:
            number = TURTLE_TEXTURE;
            break;
        case CROSSY_STONE:
            number = STONE_TEXTURE;
            break;
        default:
            break;
    }
    return number;
}

int main(void) {
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s",
                     SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in image init: %s",
                     IMG_GetError());
        exit(-1);
    }
    atexit(IMG_Quit);

    SDL_Window *window = SDL_CreateWindow(
        "Crossy Road Prototype", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s",
                     SDL_GetError());
        exit(-1);
    }

    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s",
                     SDL_GetError());
        exit(-1);
    }

    // Load player sprite
    SDL_Surface *playerSurface = IMG_Load("assets/sprite.png");
    SDL_Texture *playerTexture =
        SDL_CreateTextureFromSurface(renderer, playerSurface);
    SDL_FreeSurface(playerSurface);

    SDL_Texture *grassTexture  = IMG_LoadTexture(renderer, "assets/Grass.png");
    SDL_Texture *roadTexture   = IMG_LoadTexture(renderer, "assets/Road.png");
    SDL_Texture *waterTexture  = IMG_LoadTexture(renderer, "assets/Sea.png");
    SDL_Texture *stoneTexture  = IMG_LoadTexture(renderer, "assets/Rock.png");
    SDL_Texture *carTexture    = IMG_LoadTexture(renderer, "assets/Car.png");
    SDL_Texture *truckTexture  = IMG_LoadTexture(renderer, "assets/Truck.png");
    SDL_Texture *turtleTexture = IMG_LoadTexture(renderer, "assets/TurtleLittle.png");
    SDL_Texture *logTexture    = IMG_LoadTexture(renderer, "assets/LogLittle.png");

    SDL_Texture **textures   = malloc(sizeof(SDL_Texture *) * 9);
    textures[GRASS_TEXTURE]  = grassTexture;
    textures[ROAD_TEXTURE]   = roadTexture;
    textures[WATER_TEXTURE]  = waterTexture;
    textures[STONE_TEXTURE]  = stoneTexture;
    textures[CAR_TEXTURE]    = carTexture;
    textures[TRUCK_TEXTURE]  = truckTexture;
    textures[TURTLE_TEXTURE] = turtleTexture;
    textures[LOG_TEXTURE]    = logTexture;
    textures[PLAYER_TEXTURE] = playerTexture;

    int collision   = 0;
    int widthTiles  = WIDTH / TILE_SIZE;
    int heightTiles = HEIGHT / TILE_SIZE;
    // Initialize Crossy Road core
    CrossyMap    *map    = Crossy.create_map(heightTiles, widthTiles);
    CrossyPlayer *player = Crossy.create_player(map);

    SDL_Event event;
    int       running = 1;
    int       tick    = 0;
    while (running) {
        // Handle events
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = 0;
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_UP:
                            Crossy.move_player(map, player, CROSSY_PLAYER_UP);
                            break;
                        case SDLK_DOWN:
                            Crossy.move_player(map, player, CROSSY_PLAYER_DOWN);
                            break;
                        case SDLK_LEFT:
                            Crossy.move_player(map, player, CROSSY_PLAYER_LEFT);
                            break;
                        case SDLK_RIGHT:
                            Crossy.move_player(map, player,
                                               CROSSY_PLAYER_RIGHT);
                            break;
                    }
                    break;
            }
        }
        if (player->current_line == heightTiles - 4) {
            Crossy.slide_window(map);
            Crossy.slide_window(map);
            Crossy.slide_window(map);
            Crossy.slide_window(map);
            player->current_line = player->current_line - 4;
        }
        if (Crossy.colliding(map, player)) {
            // Handle collision
            collision++;
            SDL_Log("Collision count: %d", collision);
        }

        // Render background
        SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        // Render map (basic tiles)
        for (int y = heightTiles - 1; y >= 0; y--) {
            for (int x = 0; x < widthTiles; x++) {
                SDL_Rect tileRect = {x * TILE_OFFSET_X + (TILE_OFFSET_X * y),
                                     HEIGHT / 2 - y * TILE_OFFSET_Y +
                                         (TILE_OFFSET_Y * x),
                                     TILE_SIZE, TILE_SIZE};
                int      grdTexture =
                    get_ground_texture(map->lines[y].type, renderer);
                SDL_RenderCopy(renderer, textures[grdTexture], NULL, &tileRect);
            }
        }

        for (int y = heightTiles - 1; y >= 0; y--) {
            for (int x = 0; x < widthTiles; x++) {
                // If the tile is an obstacle
                if (map->lines[y].current_state[x]) {
                    CrossyObstacle currObstacle =
                        Crossy.type_to_obstacle(map->lines[y].type);
                    int offset = (TILE_OFFSET_X * tick) / TICK_RATE;
                    offset *= currObstacle.speed;
                    offset *=
                        (currObstacle.direction == CROSSY_MOVE_LEFT) ? -1 : 1;
                    int textureIndex =
                        get_obstacle_texture(map->lines[y].type, renderer);
                    SDL_Texture *texture  = textures[textureIndex];
                    SDL_Rect     tileRect = {
                        x * TILE_OFFSET_X + (TILE_OFFSET_X * y) + offset,
                        HEIGHT / 2 - y * TILE_OFFSET_Y + (TILE_OFFSET_Y * x) -
                            TILE_OFFSET_X + offset / 2,
                        TILE_SIZE, TILE_SIZE};

                    SDL_RenderCopy(renderer, texture, NULL, &tileRect);
                }
                if (player->current_position == x &&
                    player->current_line == y) {

                    int                playerObstacleOffset = 0;
                    CrossyObstacleType playerObstacleType =
                        map->lines[player->current_line].type;
                    if (playerObstacleType == CROSSY_TURTLE ||
                        playerObstacleType == CROSSY_LOG) {
                        playerObstacleOffset = TILE_SIZE / TICK_RATE * tick;
                        playerObstacleOffset *=
                            Crossy
                                .type_to_obstacle(
                                    map->lines[player->current_line].type)
                                .speed;
                        playerObstacleOffset *=
                            (Crossy
                                 .type_to_obstacle(
                                     map->lines[player->current_line].type)
                                 .direction == CROSSY_MOVE_LEFT)
                                ? -1
                                : 1;
                    }
                    // Render player
                    SDL_Rect playerRect = {
                        player->current_position * TILE_OFFSET_X +
                            (TILE_OFFSET_X * player->current_line) +
                            playerObstacleOffset,
                        HEIGHT / 2 - player->current_line * TILE_OFFSET_Y +
                            (TILE_OFFSET_Y * player->current_position) -
                            TILE_OFFSET_X,
                        TILE_SIZE, TILE_SIZE};
                    SDL_RenderCopy(renderer, playerTexture, NULL, &playerRect);
                }
            }
        }
        // Present the rendered frame
        SDL_RenderPresent(renderer);

        SDL_Delay(DELAY); // Delay to control frame rate
        tick++;
        if (tick % TICK_RATE == 0) {
            Crossy.move_obstacles(map, player);
            tick = 0;
        }
    }

    // Cleanup
    SDL_DestroyTexture(playerTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    return 0;
}

#endif
