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

int get_ground_texture(CrossyObstacleType type);
int get_obstacle_texture(CrossyObstacleType type);
int playGame(SDL_Renderer *renderer, int mode);

void renderObstaclesAndPlayer(CrossyMap *map, int obstacle_current_tick,
                              SDL_Texture **textures, SDL_Renderer *renderer,
                              CrossyPlayer *player,
                              SDL_Texture  *playerTextures[4],
                              int           currentDirection, int offsetCameraX,
                                int offsetCameraY);

void renderMapTiles(CrossyMap *map, SDL_Renderer *renderer,
                    SDL_Texture **textures, int offsetCameraX,
                    int offsetCameraY);

void renderObstacle(CrossyMap *map, int y, int obstacle_current_tick,
                    SDL_Texture **textures, int x, SDL_Renderer *renderer, int offsetCameraX, int offsetCameraY);

void renderPlayer(CrossyPlayer *player, int playerObstacleOffset,
                  int playerElevation, SDL_Renderer *renderer,
                  SDL_Texture *playerTextures[4], int currentDirection, int offsetCameraX,
                    int offsetCameraY);

void renderScore(CrossyPlayer * player, SDL_Renderer * renderer);
