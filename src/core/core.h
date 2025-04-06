/** core.h
 *
 * Core of the Crossy Road game logic.
 */

#ifndef CROSSY_H
#define CROSSY_H

#include <stdbool.h>
#include <stdlib.h>

// Macro definition

/* Size of a line in the game map */
#define CROSSY_LINE_SIZE 8
/* Number of obstacles in the game */
#define CROSSY_NUMBER_OF_OBSTACLES 5

/**
 * @brief The possible movement directions for obstacles
 */
typedef enum CrossyDirection {
    /* When the obstacle shouldn't move */
    CROSSY_NO_MOVE,
    /* When the obstacle should move left */
    CROSSY_LEFT,
    /* When the obstacle should move right */
    CROSSY_RIGHT,
} CrossyDirection;

/**
 * @brief The possible movement directions for the player
 */
typedef enum CrossyPlayerDirection {
    /* Player moves up (forward) */
    CROSSY_PLAYER_UP,
    /* Player moves down (backward) */
    CROSSY_PLAYER_DOWN,
    /* Player moves left */
    CROSSY_PLAYER_LEFT,
    /* Player moves right */
    CROSSY_PLAYER_RIGHT,
} CrossyPlayerDirection;

/**
 * @brief An obstacle type with its properties
 */
typedef struct CrossyObstacle {
    /* Name of the obstacle */
    char *name;
    /* Moving direction of the obstacle */
    CrossyDirection direction;
    /* Moving speed of the obstacle */
    int speed;
    /*.If the obstacle is safe, the whole line is an obstacle and stepping on
     * the obstacle is fine */
    bool safe;
} CrossyObstacle;

/**
 * @brief The player's state
 */
typedef struct CrossyPlayer {
    /* The line the player is currently in */
    int current_line;
    /* The position of the player in the current line */
    int current_position;
    /* Total number of lines the player crossed */
    int score;
} CrossyPlayer;

/**
 * @brief A single line in the game map
 */
typedef struct CrossyLine {
    /* The type of obstacles to find in the line */
    CrossyObstacle type;
    /* If an obstacle is currently at the given index */
    bool current_state[CROSSY_LINE_SIZE];
} CrossyLine;

/**
 * @brief A game map
 */
typedef struct CrossyMap {
    /* Size of the last batch created */
    size_t current_batch;
    /* Size of the sliding window */
    size_t window;
    /* The actual lines data */
    CrossyLine *lines;
} CrossyMap;

extern const CrossyObstacle CROSSY_OBSTACLES[CROSSY_NUMBER_OF_OBSTACLES];

/**
 * @brief Return a random obstacle type from the predefined obstacles
 * @return Randomly selected Obstacle
 */
CrossyObstacle crossy_get_random_obstacle(void);

/**
 * @brief Generate an empty line with random obstacle type
 * @return Newly generated Line
 */
CrossyLine crossy_generate_line(void);

/**
 * @brief Create a map with the specified window size
 * @param window Size of the sliding window
 * @return Newly created Map
 */
CrossyMap *crossy_create_map(int window);

/**
 * @brief Free all resources associated with the map
 * @param map Pointer to the Map to destroy
 */
void crossy_destroy_map(CrossyMap *map);

/**
 * @brief Move obstacles in a single line according to their direction and speed
 * @param line Pointer to the Line to update
 */
void crossy_move_obstacles_in_line(CrossyLine *line);

/**
 * @brief Move all obstacles in the map
 * @param map Pointer to the Map to update
 */
void crossy_move_obstacles(CrossyMap *map);

/**
 * @brief Slide the window up, generating new lines as needed
 * @param map Pointer to the Map to update
 */
void crossy_slide_window(CrossyMap *map);

/**
 * @brief Create a new player at starting position
 * @return New player instance
 */
CrossyPlayer *crossy_create_player(void);

/**
 * @brief Move the player in the specified direction
 * @param map Pointer to the current map
 * @param player Pointer to the player to move
 * @param direction Direction to move the player
 * @return true if movement successful, false if invalid or collision
 */
bool crossy_move_player(CrossyMap *map, CrossyPlayer *player,
                        CrossyPlayerDirection direction);

/**
 * @brief Check if the player is colliding with an obstacle
 * @param map Pointer to the current map
 * @param player Pointer to the player to check
 * @return `true` if game is over, `false` if safe
 */
bool crossy_colliding(CrossyMap *map, CrossyPlayer *player);

typedef struct CrossyDirectionEnum {
    /* When the obstacle shouldn't move */
    CrossyDirection NO_MOVE;
    /* When the obstacle should move left */
    CrossyDirection LEFT;
    /* When the obstacle should move right */
    CrossyDirection RIGHT;
} CrossyDirectionEnum;

typedef struct CrossyPlayerDirectionEnum {
    /* Player moves up (forward) */
    CrossyPlayerDirection UP;
    /* Player moves down (backward) */
    CrossyPlayerDirection DOWN;
    /* Player moves left */
    CrossyPlayerDirection LEFT;
    /* Player moves right */
    CrossyPlayerDirection RIGHT;
} CrossyPlayerDirectionEnum;

// Create a module structure to export all functions, variables and types
typedef struct CrossyModule {
    // Constants
    /* Size of a line in the game map */
    int LINE_SIZE;
    /* Number of obstacles in the game */
    int NUMBER_OF_OBSTACLES;
    /* Predefined obstacles */
    const CrossyObstacle OBSTACLES[CROSSY_NUMBER_OF_OBSTACLES];

    // Enums
    /* The direction enum for obstacles */
    CrossyDirectionEnum Direction;
    /* The direction enum for player */
    CrossyPlayerDirectionEnum PlayerDirection;

    // Functions
    /**
     * @brief Generate a random integer between start and end (excluded)
     * @param start The minimum value (included)
     * @param end The maximum value (excluded)
     * @return Random integer between start and end
     *
     */
    int (*randint)(int start, int end);
    /**
     * @brief Return a random obstacle type from the predefined obstacles
     * @return Randomly selected CrossyObstacle
     *
     */
    CrossyObstacle (*get_random_obstacle)(void);
    /**
     * @brief Generate an empty line with random obstacle type
     * @return Newly generated CrossyLine
     *
     */
    CrossyLine (*generate_line)(void);
    /**
     * @brief Create a map with the specified window size
     * @param window Size of the sliding window
     * @return Newly created CrossyMap
     *
     */
    CrossyMap *(*create_map)(int window);
    /**
     * @brief Free all resources associated with the map
     * @param map Pointer to the CrossyMap to destroy
     *
     */
    void (*destroy_map)(CrossyMap *map);
    /**
     * @brief Move all obstacles in the map
     * @param map Pointer to the CrossyMap to update
     *
     */
    void (*move_obstacles)(CrossyMap *map);
    /**
     * @brief Slide the window up, generating new lines as needed
     * @param map Pointer to the CrossyMap to update
     *
     */
    void (*slide_window)(CrossyMap *map);

    /**
     * @brief Create a new player at starting position
     * @return New player instance
     */
    CrossyPlayer *(*create_player)(void);

    /**
     * @brief Move the player in the specified direction
     * @param map Pointer to the current map
     * @param player Pointer to the player to move
     * @param direction Direction to move the player
     * @return true if movement successful, false if invalid or collision
     */
    bool (*move_player)(CrossyMap *map, CrossyPlayer *player,
                        CrossyPlayerDirection direction);

    /**
     * @brief Check if the player is colliding with an obstacle
     * @param map Pointer to the current map
     * @param player Pointer to the player to check
     * @return `true` if game is over, `false` if safe
     */
    bool (*colliding)(CrossyMap *map, CrossyPlayer *player);

} CrossyModule;

/* Core implementation of the game logic */
extern const CrossyModule Crossy;

#endif /* CROSSY_H */
