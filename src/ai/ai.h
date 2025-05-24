#ifndef CROSSY_AI_H
#define CROSSY_AI_H

#include "../core/core.h"

/**
 * @brief The main loop of the AI with a greedy approch — creates map/player and plays until collision.
 */
void ai_plays_g(void);

/**
 * @brief Chooses the next direction to move, based on the map and player state and a greedy approch.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_g(CrossyMap *map, CrossyPlayer *player);

/**
 * @brief The main loop of the AI with a lookahead approch — creates map/player and plays until collision.
 */
void ai_plays_la(void);

/**
 * @brief Chooses the next direction to move, based on the map and player state and a lookahead approch.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_la(CrossyMap *map, CrossyPlayer *player);

#endif // CROSSY_AI_H
