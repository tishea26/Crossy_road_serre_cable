#include "../../core/core.h"
#include "../../core/map.h"
#include "../../core/obstacle.h"
#include "../../core/player.h"
#include "constants.h"
#include "game.h"
#include "titleScreen.h"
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

#ifndef TESTING

int main(void) {
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s",
                     SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    if (TTF_Init() < 0) {
        printf("SDL_ttf could not initialize! TTF_Error: %s\n", TTF_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in image init: %s",
                     IMG_GetError());
        exit(-1);
    }
    atexit(IMG_Quit);

    SDL_Window *window = SDL_CreateWindow("Blocky Road", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT,
                                          SDL_WINDOW_SHOWN);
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
    int type = 0; // 0 is for the title screen, 1 is for the game (player), 2 is
                  // for the game, (AI), 3 is for quitting
    SDL_Event event;
    while (type != 3) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                type = 3;
            }
            switch (type) {
                case 0:
                    type = setTitleScreen(renderer, type);
                    break;
                case 1:
                    type = playGame(renderer, type);
                    break;
                case 2:
                    type = playGame(renderer, type);
                    break;
                default:
                    break;
            }
            printf("Mode: %d\n", type);
        }
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();

    return 0;
}

#endif
