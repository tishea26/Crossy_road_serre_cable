# Map documentation

## Index

- [Index](#index)
- [Player](#player)
- [Movement](#movement)
- [Collision](#collision)

## Player

The player is represented by the `CrossyPlayer` struct, defined in `core/player.h`.

A `CrossyPlayer` has a position and a score (and other internal attributes).

The position is represented by the `current_line` and `current_position` attributes, which represent the line and the position in the line, respectively. The `current_line` is an index in the `CrossyMap.lines` array, and the `current_position` is an index in the `CrossyLine.current_state` array.

## Movement

The player can move in four directions: up, down, left, and right. The movement is handled by the `crossy_move_player` function, which takes a `CrossyMap` pointer, a `CrossyPlayer` pointer and a `CrossyPlayerDirection` enum value as arguments.

The `CrossyPlayerDirection` enum defines the four possible directions:

```c
typedef enum {
    CROSSY_PLAYER_UP,
    CROSSY_PLAYER_DOWN,
    CROSSY_PLAYER_LEFT,
    CROSSY_PLAYER_RIGHT
} CrossyPlayerDirection;
```

This function should handle situations where the obstacle is blocking the player's movement (with a stone for example) or when the player is trying to move out of bounds (for example, trying to move left when the player is already at the leftmost position in the line).

Beware that the player can collide with obstacles (or it wouldn't die), so after a movement is made, the user should check with the following function if it collided with an obstacle.

## Collision

To check if the player has collided with an obstacle, the `crossy_colliding` function is used. This function takes a `CrossyMap` pointer and a `CrossyPlayer` pointer as arguments and returns a boolean value indicating whether the player is currently colliding with an obstacle.
