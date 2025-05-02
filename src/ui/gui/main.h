#pragma once
void renderPart(SDL_Renderer *renderer, int heightTiles, int widthTiles,
                CrossyMap *map, SDL_Texture **textures, int tick,
                CrossyPlayer *player, SDL_Texture *playerTexture);
