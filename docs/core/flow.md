# Flow

To summarize, here is a typical game loop:

```c
while (!dead) {
  Crossy.move_player(map, player, Crossy.PlayerDirection.UP);
  bool player_out_of_map = Crossy.slide_window(map, player);
  if (player_out_of_map) {
    /* GAME OVER */
  }
  player_out_of_map = Crossy.move_obstacles(map, player);
  if (player_out_of_map) {
    /* GAME OVER */
  }
  bool collision = Crossy.colliding(map, player);
  if (collision) {
    /* GAME OVER */
  }
}
```
