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

int *get_ground_texture(CrossyObstacleType type, SDL_Renderer *renderer);
int *get_obstacle_texture(CrossyObstacleType type, SDL_Renderer *renderer);
int  playGame(SDL_Renderer *renderer, int mode);
