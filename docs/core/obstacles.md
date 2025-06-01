# Obstacles documentation

## Index

- [Index](#index)
- [Obstacles](#obstacles)
- [Moving obstacles](#moving-obstacles)

## Obstacles

Obstacles are represented by the `CrossyObstacle` struct, defined in `core/obstacles.h`.

For the sake of memory efficiency, the `CrossyObstacle` object is not stored in each line, but rather a enum `CrossyObstacleType` is used to represent the type of the obstacle in the `CrossyLine` struct. The `CrossyObstacleType` enum defines the different types of obstacles that can be present in the game, such as cars, stones, and water.

To get the details of the obstacle, one should use the `crossy_type_to_obstacle` function, which takes a `CrossyObstacleType` enum value and returns a pointer to a `CrossyObstacle` object. This object contains the details of the obstacle, such as its speed and length.

## Moving obstacles

To move the obstacles, the `crossy_move_obstacles` function is used.

This function takes a `CrossyMap` pointer and a `CrossyPlayer` pointer as arguments and returns a boolean value indicating whether the player has moved out of the map (for example, when ON a moving object).
