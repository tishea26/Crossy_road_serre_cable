
#if SDL_ROOT_IS_INCLUDED
#include <SDL.h>
#else
#include <SDL2/SDL.h>
#endif
#include <stdbool.h>
#include <stdio.h>

int setTitleScreen(SDL_Renderer *renderer, int mode);
