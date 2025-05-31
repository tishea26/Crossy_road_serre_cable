#ifndef CROSSY_AI_H
#define CROSSY_AI_H

#include "../core/core.h"

/**
 * @brief The main loop of the AI — creates map/player and plays until
 * collision.
 */
void ai_plays(void);

/**
 * @brief Chooses the next direction to move, based on the map and player state.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction(CrossyMap *map, CrossyPlayer *player);

#endif // CROSSY_AI_H