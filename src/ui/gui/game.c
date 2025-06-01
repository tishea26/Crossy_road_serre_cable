#include "../../ai/ai.h"
#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/obstacle.h"
#include "../../core/player.h"
#include "constants.h"
#include <stdio.h>

#if SDL_ROOT_IS_INCLUDED
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#else
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#endif

int get_ground_texture(CrossyObstacleType type) {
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

void create_text(SDL_Renderer *renderer, char *text, int x, int y, int size) {
    TTF_Font    *crossyFont   = TTF_OpenFont("assets/font/crossy.ttf", size);
    SDL_Color    color        = {0, 0, 0, 255};
    SDL_Surface *surfaceScore = TTF_RenderText_Solid(crossyFont, text, color);

    SDL_Texture *score = SDL_CreateTextureFromSurface(renderer, surfaceScore);
    if (surfaceScore == NULL || score == NULL) {
        fprintf(stderr, "Error creating texture from surface: %s\n",
                SDL_GetError());
        TTF_CloseFont(crossyFont);
        return;
    }
    SDL_Rect     textRect = {x, y, surfaceScore->w, surfaceScore->h};
    SDL_RenderCopy(renderer, score, NULL, &textRect);
    SDL_FreeSurface(surfaceScore);
    SDL_DestroyTexture(score);
    TTF_CloseFont(crossyFont);
}

int get_obstacle_texture(CrossyObstacleType type) {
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

int playerMoves(SDL_Event *event, CrossyMap *map, CrossyPlayer *player,
                int currentDirection) {
    switch (event->key.keysym.sym) {
        case SDLK_UP:
            Crossy.move_player(map, player, CROSSY_PLAYER_UP);
            currentDirection = 0;
            break;
        case SDLK_DOWN:
            Crossy.move_player(map, player, CROSSY_PLAYER_DOWN);
            currentDirection = 1;
            break;
        case SDLK_LEFT:
            Crossy.move_player(map, player, CROSSY_PLAYER_LEFT);
            currentDirection = 2;
            break;
        case SDLK_RIGHT:
            Crossy.move_player(map, player, CROSSY_PLAYER_RIGHT);
            currentDirection = 3;
            break;
    }
    return currentDirection;
}

int crossyDirectionToInt(CrossyPlayerDirection direction) {
    int currentDirection = 0;
    switch (direction) {
        case CROSSY_PLAYER_UP:
            currentDirection = 0;
            break;
        case CROSSY_PLAYER_DOWN:
            currentDirection = 1;
            break;
        case CROSSY_PLAYER_LEFT:
            currentDirection = 2;
            break;
        case CROSSY_PLAYER_RIGHT:
            currentDirection = 3;
            break;
    }
    return currentDirection;
}

int playGame(SDL_Renderer *renderer, int mode) {

    SDL_Texture *playerUpTexture =
        IMG_LoadTexture(renderer, "assets/player/PlayerUp.png");
    SDL_Texture *playerDownTexture =
        IMG_LoadTexture(renderer, "assets/player/PlayerDown.png");
    SDL_Texture *playerLeftTexture =
        IMG_LoadTexture(renderer, "assets/player/PlayerLeft.png");
    SDL_Texture *playerRightTexture =
        IMG_LoadTexture(renderer, "assets/player/PlayerRight.png");

    SDL_Texture *playerTextures[4] = {playerUpTexture, playerDownTexture,
                                      playerLeftTexture, playerRightTexture};

    SDL_Texture *grassTexture =
        IMG_LoadTexture(renderer, "assets/ground/Grass.png");
    SDL_Texture *roadTexture =
        IMG_LoadTexture(renderer, "assets/ground/Road.png");
    SDL_Texture *waterTexture =
        IMG_LoadTexture(renderer, "assets/ground/Sea.png");
    SDL_Texture *stoneTexture =
        IMG_LoadTexture(renderer, "assets/ground/Rock.png");
    SDL_Texture *carTexture =
        IMG_LoadTexture(renderer, "assets/obstacles/Car.png");
    SDL_Texture *truckTexture =
        IMG_LoadTexture(renderer, "assets/obstacles/Truck.png");
    SDL_Texture *turtleTexture =
        IMG_LoadTexture(renderer, "assets/obstacles/TurtleLittle.png");
    SDL_Texture *logTexture =
        IMG_LoadTexture(renderer, "assets/obstacles/LogLittle.png");

    SDL_Texture **textures   = malloc(sizeof(SDL_Texture *) * 9);
    textures[GRASS_TEXTURE]  = grassTexture;
    textures[ROAD_TEXTURE]   = roadTexture;
    textures[WATER_TEXTURE]  = waterTexture;
    textures[STONE_TEXTURE]  = stoneTexture;
    textures[CAR_TEXTURE]    = carTexture;
    textures[TRUCK_TEXTURE]  = truckTexture;
    textures[TURTLE_TEXTURE] = turtleTexture;
    textures[LOG_TEXTURE]    = logTexture;

    int collision = 0;
    // Initialize Crossy Road core
    CrossyMap    *map    = Crossy.create_map(HEIGTH_TILES, WIDTH_TILES);
    CrossyPlayer *player = Crossy.create_player(map);

    int currentDirection = 0;

    SDL_Event event;
    int       running               = 1;
    int       obstacle_current_tick = 0;
    int       player_current_tick   = 0;
    int       collideColorFactor    = 0;

    int playerPositionArray[FRAME_BUFFER][2];
    int playerCursor = 0;
    for (int i = 0; i < FRAME_BUFFER; i++) {
        playerPositionArray[i][0] = 0;
        playerPositionArray[i][1] = 0;
    }
    while (running) {

        // Move the obstacles first
        if (collision <= 0) {
            obstacle_current_tick++;
            if (obstacle_current_tick % OBSTACLES_TICK_RATE == 0) {
                Crossy.move_obstacles(map, player);
                obstacle_current_tick = 0;
            }
            player_current_tick++;
            if (player_current_tick % PLAYER_TICK_RATE == 0) {
                player_current_tick = 0;
            }
        }

        bool playerCollision = Crossy.colliding(map, player);
        if (playerCollision) {
            // Handle collision
            collision++;
            collideColorFactor = 10;
        }

        // Handle events
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = 0;
                    mode    = 3; // Set mode to quit
                    break;
                case SDL_KEYDOWN:
                    // Switch for the game keys
                    if (collision <= 0) {
                        if (mode == 1) {
                            currentDirection = playerMoves(&event, map, player,
                                                           currentDirection);
                        }
                    }
                    switch (event.key.keysym.sym) {
                        case SDLK_r:
                            running = 0; // Restart the game
                            break;
                        case SDLK_ESCAPE:
                            running = 0;
                            mode    = 0; // Set mode to title screen
                            break;
                    }
                    break;
            }
        }
        if (obstacle_current_tick % OBSTACLES_TICK_RATE == 0) {
            if (collision <= 0) {
                if (mode == 2) {
                    CrossyPlayerDirection direction = choose_direction_la(map, player);
                    currentDirection =
                        crossyDirectionToInt(direction); // Convert to int
                    Crossy.move_player(map, player, direction);
                }
            }
        }
        // Check slide window first for animation and collision
        if (player->current_line == HEIGHT / TILE_SIZE) {
            Crossy.slide_window(map, player);
            Crossy.slide_window(map, player);
        }
        

        // Render background
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 119 + (collideColorFactor * 10), 230,
                               113, SDL_ALPHA_OPAQUE);
        // Set the color for the collision effect
        if (collideColorFactor > 0) {
            collideColorFactor--;
        }

        // Render map (basic tiles)
        for (int y = HEIGTH_TILES - 1; y >= 0; y--) {
            for (int x = 0; x < WIDTH_TILES; x++) {
                SDL_Rect tileRect   = {x * TILE_OFFSET_X + (TILE_OFFSET_X * y),
                                       HEIGHT / 2 - y * TILE_OFFSET_Y +
                                           (TILE_OFFSET_Y * x),
                                       TILE_SIZE, TILE_SIZE};
                int      grdTexture = get_ground_texture(map->lines[y].type);
                SDL_RenderCopy(renderer, textures[grdTexture], NULL, &tileRect);
            }
        }

        for (int y = HEIGTH_TILES - 1; y >= 0; y--) {
            for (int x = 0; x < WIDTH_TILES; x++) {
                // If the tile is an obstacle
                if (map->lines[y].current_state[x]) {
                    CrossyLine     currentLine = map->lines[y];
                    double         offset      = 0;
                    CrossyObstacle currObstacle =
                        Crossy.type_to_obstacle(map->lines[y].type);
                    if (currObstacle.tick_interval != 0) {
                        offset = (TILE_OFFSET_X / currObstacle.tick_interval) *
                                 (map->tick % currObstacle.tick_interval);
                        offset += (TILE_OFFSET_X / currObstacle.tick_interval) /
                                  OBSTACLES_TICK_RATE * obstacle_current_tick;
                        offset *= (currentLine.direction == CROSSY_MOVE_LEFT)
                                      ? -1
                                      : 1;
                    }
                    int textureIndex = get_obstacle_texture(map->lines[y].type);
                    SDL_Texture *texture  = textures[textureIndex];
                    SDL_Rect     tileRect = {
                        x * TILE_OFFSET_X + (TILE_OFFSET_X * y) + offset,
                        HEIGHT / 2 - y * TILE_OFFSET_Y + (TILE_OFFSET_Y * x) -
                            TILE_OFFSET_X + offset / 2,
                        TILE_SIZE, TILE_SIZE};

                    SDL_RenderCopy(renderer, texture, NULL, &tileRect);
                }
                // Si la position actuelle dans la boucle est la même que celle
                // du joueur
                if (player->current_position == x &&
                    player->current_line == y) {

                    CrossyLine         currentLine          = map->lines[y];
                    int                playerObstacleOffset = 0;
                    int                playerElevation      = 0;
                    CrossyObstacleType playerObstacleType =
                        map->lines[player->current_line].type;
                    CrossyObstacle currObstacle =
                        Crossy.type_to_obstacle(playerObstacleType);
                    // Si l'obstacle est un obstacle mobile (Log ou Turtle)
                    if (playerObstacleType == CROSSY_TURTLE ||
                        playerObstacleType == CROSSY_LOG) {
                        playerObstacleOffset =
                            (TILE_OFFSET_X / currObstacle.tick_interval) *
                            (map->tick % currObstacle.tick_interval);
                        playerObstacleOffset +=
                            (TILE_OFFSET_X / currObstacle.tick_interval) /
                            OBSTACLES_TICK_RATE * obstacle_current_tick;
                        playerObstacleOffset *=
                            (currentLine.direction == CROSSY_MOVE_LEFT) ? -1
                                                                        : 1;
                        playerElevation = TILE_OFFSET_Y;
                    }

                    int posX = player->current_position * TILE_OFFSET_X +
                               (TILE_OFFSET_X * player->current_line) +
                               playerObstacleOffset;
                    int posY = HEIGHT / 2 -
                               player->current_line * TILE_OFFSET_Y +
                               (TILE_OFFSET_Y * player->current_position) -
                               TILE_OFFSET_X + playerObstacleOffset / 2 -
                               playerElevation;
                    // We add the new position
                    playerPositionArray[playerCursor][0] = posX;
                    playerPositionArray[playerCursor][1] = posY;
                    playerCursor++;
                    if (playerCursor >= FRAME_BUFFER) {
                        playerCursor = 0;
                    }
                    int posMeanX = 0;
                    int posMeanY = 0;
                    for (int i = 0; i < FRAME_BUFFER; i++) {
                        posMeanX += playerPositionArray[i][0];
                        posMeanY += playerPositionArray[i][1];
                    }
                    posMeanX /= FRAME_BUFFER;
                    posMeanY /= FRAME_BUFFER;
                    // Render player
                    SDL_Rect playerRect = {posMeanX, posMeanY, PLAYER_SIZE_X,
                                           PLAYER_SIZE_Y};
                    SDL_RenderCopy(renderer, playerTextures[currentDirection],
                                   NULL, &playerRect);
                }
            }
        }

        SDL_Delay(DELAY); // Delay to control frame rate
                          // If the player didn't die, move the obstacles
        if (collision > 0) {
            // There is a collision, so let's add a death screen hehe
            create_text(renderer, "Game Over", 10, HEIGHT - TILE_SIZE - 10,
                        TILE_SIZE / 2);
            create_text(renderer, "Press R to restart", 10,
                        HEIGHT - TILE_SIZE / 2 - 10, TILE_SIZE / 2);
        }

        // Render the score
        char *scoreInt = malloc(sizeof(char) * 6);
        sprintf(scoreInt, "%ld", player->score);
        create_text(renderer, scoreInt, 10, 0, TILE_SIZE / 2);

        // Present the rendered frame
        SDL_RenderPresent(renderer);
        free(scoreInt);
    }
    free(textures);
    SDL_DestroyTexture(playerUpTexture);
    SDL_DestroyTexture(playerDownTexture);
    SDL_DestroyTexture(playerLeftTexture);
    SDL_DestroyTexture(playerRightTexture);
    SDL_DestroyTexture(grassTexture);
    SDL_DestroyTexture(roadTexture);
    SDL_DestroyTexture(waterTexture);
    SDL_DestroyTexture(stoneTexture);
    SDL_DestroyTexture(carTexture);
    SDL_DestroyTexture(truckTexture);
    SDL_DestroyTexture(turtleTexture);
    SDL_DestroyTexture(logTexture);
    Crossy.destroy_player(player);
    Crossy.destroy_map(map);

    return mode;
}

