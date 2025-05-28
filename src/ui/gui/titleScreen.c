#include "constants.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if SDL_ROOT_IS_INCLUDED
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#else
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#endif

int setTitleScreen(SDL_Renderer *renderer, int mode) {

    int minSize = WIDTH < HEIGHT ? WIDTH : HEIGHT;
    int maxSize = WIDTH > HEIGHT ? WIDTH : HEIGHT;
    // Load the background texture
    SDL_Texture *backgroundTexture =
        IMG_LoadTexture(renderer, "assets/core/titleBackground.png");
    if (!backgroundTexture) {
        fprintf(stderr, "Failed to load background texture: %s\n",
                IMG_GetError());
        return 2;
    }

    double sineWaveOffset = 0;
    // Load the title screen texture
    SDL_Texture *titleTexture =
        IMG_LoadTexture(renderer, "assets/core/BlockyRoadTitlePage.png");
    if (!titleTexture) {
        fprintf(stderr, "Failed to load title screen texture: %s\n",
                IMG_GetError());
        return 3;
    }

    // Handle events (e.g., waiting for a key press)
    SDL_Event event;
    int       running = 1;
    while (running) {
        SDL_RenderClear(renderer);
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
                mode    = 3; // Set mode to quit
            } else if (event.key.keysym.sym == SDLK_p) {
                // Handle key press to exit the title screen
                running = 0;
                mode    = 1; // Set mode to game
            } else if (event.key.keysym.sym == SDLK_o) {
                // Handle key press to exit the title screen
                running = 0;
                mode    = 2; // Set mode to AI game
            } else if (event.key.keysym.sym == SDLK_ESCAPE) {
                running = 0;
                mode    = 3; // Set mode to quit the game
            }
        }
        // Render the background
        SDL_Rect backgroundRect = {.x = 0, .y = 0, .w = maxSize, .h = maxSize};
        SDL_RenderCopy(renderer, backgroundTexture, NULL, &backgroundRect);

        // Render the title screen
        SDL_Rect titleRect = {.x = (WIDTH - minSize) / 2,
                              .y = (HEIGHT - minSize) / 2 +
                                   (sin(sineWaveOffset) * 10),
                              .w = minSize,
                              .h = minSize};
        SDL_RenderCopy(renderer, titleTexture, NULL, &titleRect);
        sineWaveOffset += 0.1;
        // Present the renderer
        SDL_RenderPresent(renderer);
        SDL_Delay(DELAY); // Delay to control frame rate
    }

    // Clean up
    SDL_DestroyTexture(titleTexture);
    return mode;
}
