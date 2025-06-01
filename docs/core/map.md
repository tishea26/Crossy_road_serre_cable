# Map documentation

## Index

- [Index](#index)
- [Lines](#lines)
- [Map](#map)
  - [Window](#window)
  - [Destroying the map](#destroying-the-map)
  - [Obstacles](#obstacles)
    - [Speed](#speed)

## Lines

Each `line` in the map is of type `CrossyLine`, defined in `core/map.h`.

A `CrossyLine` has a type (from the `CrossyObstacleType` enum), a direction and an array of booleans. The boolean in `CrossyLine.current_state[i]` represents of the i-th cell in the line is occupied by an obstacle. The type of the obstacle is defined by `CrossyLine.type`.

For example, the following line:

```plaintext
 ┌────┬────┬────┬────┬────┬────┬────┬────┐
 │▒▒▒▒│    │    │▒▒▒▒│    │    │    │▒▒▒▒│
 └────┴────┴────┴────┴────┴────┴────┴────┘
```

With `▒▒▒▒` representing a cell occupied with a car, would be represented as:

```c
CrossyLine line = {
    .type = CROSSY_CAR,
    .direction = CROSSY_MOVE_RIGHT, // or CROSSY_MOVE_LEFT
    .current_state = {1, 0, 0, 1, 0, 0, 0, 1},
};
```

> [!WARNING]  
> Beware that although the `CrossyLine` struct itself is allocated on the stack, the `current_state` array is allocated on the heap, so it must be freed when no longer needed. There is a `crossy_destroy_line` function that does this for you and this is called when the `CrossyMap` is destroyed (see [below](#destroying-the-map)).

## Map

The lines are then stored in an array of `CrossyLine` objects, in the `lines` attribute of the `CrossyMap` struct.

As the game progresses, the lines are generated and destroyed.

### Window

Because the lines are generated in batches, the user should only be able to see a portion of the lines at a time.

The specific number of lines is accessible through the `CrossyMap.window_size` and is defined when initializing the map.

The actual number of lines in the map is

```plaintext
window_size + CROSSY_MAX_BATCH_SIZE
```

To refresh the lines in the map, the user should call the `crossy_slide_window` function, which will generate new lines and destroy old ones when needed.

> [!NOTE]  
> The `crossy_slide_window` function should be called at each frame of the game loop, so that the lines are updated in real time.

This function returns a boolean value indicating whether the player has moved out of the map (for example when at the bottom of the map). If the player has moved out of the map, the game should end.

### Destroying the map

To destroy the map, the user should call the `crossy_destroy_map` function, which will free all the lines in the map and the map itself.

### Obstacles

For the sake of space and performance, each obstacle type is stored by an enumeration value in the `CrossyLine`.

The actual details of the obstacle needs to be retrieved by the `crossy_type_to_obstacle` function, which will return a `CrossyObstacle` struct, defined in `core/obstacle.h`.

#### Speed

The `CrossyMap` keeps a tick counter that is incremented at each frame, and the speed of the obstacles is calculated based on this tick counter.

An obstacle has a `tick_interval` attribute, which is the number of ticks between each movement of the obstacle.
