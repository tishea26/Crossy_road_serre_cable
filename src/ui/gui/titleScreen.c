#include "constants.h"
#include <stdio.h>
#include <stdbool.h>

#if SDL_ROOT_IS_INCLUDED
#include <SDL.h>
#include <SDL_image.h>
#else
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#endif


int setTitleScreen(SDL_Renderer *renderer, int mode) {
    // Load the title screen texture
    SDL_Texture *titleTexture = IMG_LoadTexture(renderer, "assets/sprite.png");
    if (!titleTexture) {
        fprintf(stderr, "Failed to load title screen texture: %s\n", IMG_GetError());
        return 3;
    }

    // Clear the renderer
    SDL_RenderClear(renderer);

    // Render the title screen
    SDL_Rect titleRect = {0, 0, WIDTH, HEIGHT};
    SDL_RenderCopy(renderer, titleTexture, NULL, &titleRect);

    // Present the renderer
    SDL_RenderPresent(renderer);


    // Handle events (e.g., waiting for a key press)
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
                mode = 3; // Set mode to quit
            } else if (event.key.keysym.sym == SDLK_p) {
                // Handle key press to exit the title screen
                running = 0;
                mode = 1; // Set mode to game
            } else if (event.key.keysym.sym == SDLK_ESCAPE) {
                running = 0;
                mode = 3; // Set mode to quit the game
            }
        }
    }
    // Clean up
    SDL_DestroyTexture(titleTexture);
    return mode;
}