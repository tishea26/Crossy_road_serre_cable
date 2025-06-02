# AI

## Index

- [Index](#index)
- [Overview](#overview)
  - [Paths](#paths)
- [AI Algorithms](#ai-algorithms)
- [Usage](#usage)
  - [Greedy (`choose_direction_g`)](#greedy-choose_direction_g)
  - [Lookahead `choose_direction_la`](#lookahead-choose_direction_la)
  - [Lookahead optimized `choose_direction_la_opti`](#lookahead-optimized-choose_direction_la_opti)
  - [Integration Tips](#integration-tips)
  - [Return Values](#return-values)
- [Algorithm Details](#algorithm-details)
  - [Greedy AI](#greedy-ai)

## Overview

This document describes the AI component of the project.

### Paths

A **path** is a list of moves with a cost value, a direction and a pointer to the next move (linked list).

A **Path_List** is a linked list of paths to group multiple paths together.

## AI Algorithms

There are three algorithms implemented:

1. **Greedy AI** - Fast
2. **Lookahead AI** - Looks ahead up to 3 moves but can be slow
3. **Optimized Lookahead AI** - Enhanced lookahead algorithm

## Usage

### Greedy (`choose_direction_g`)

**Purpose:** Fast, rule-based AI decision making  
**Best for:** Real-time gameplay, low-power devices
**Returns:** `CrossyPlayerDirection` - the next move the AI should make

```c
CrossyPlayerDirection move = choose_direction_g(current_map, ai_player);
```

### Lookahead `choose_direction_la`

**Purpose:** Smart AI with 3-step lookahead planning  
**Best for:** Real gameplay with moderate complexity

```c
CrossyPlayerDirection move = choose_direction_la(current_map, ai_player);
```

### Lookahead optimized `choose_direction_la_opti`

**Purpose:** 5-step lookahead and optimization  
**Best for:** Real gameplay but may not be the smartest

```c
CrossyPlayerDirection move = choose_direction_la_opti(current_map, ai_player);
```

### Integration Tips

1. **Error Handling:** All functions return valid `CrossyPlayerDirection` values, so no additional error checking is needed
2. **Memory Management:** The AI functions handle all memory allocation and cleanup internally
3. **Thread Safety:** These functions create temporary copies of game state, so they won't modify your original map or player data
4. **Performance:** Call these functions once per AI turn, not every frame

### Return Values

All AI functions return one of these `CrossyPlayerDirection` values:

- `CROSSY_PLAYER_UP`
- `CROSSY_PLAYER_DOWN`
- `CROSSY_PLAYER_LEFT`
- `CROSSY_PLAYER_RIGHT`
- `CROSSY_PLAYER_NO_MOVE`

## Algorithm Details

### Greedy AI

Here are the priorities for the Greedy AI:

1. Move up if safe
2. Move toward center of the map (safer position)
3. Stay in place if current position safe
4. Move laterally to avoid immediate danger
5. Move backward if needed
6. Move forward by default
