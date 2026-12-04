# CPro Project — Monsoon 2026
  
### Student Details
- **Name:** Bidipto Basak
- **Roll Number:** 2026113004
  
---

### Project Details

Two Player Quoridor Game
---

Player 1 starts at the top of the 9×9 board and aims for the bottom row. Player 2 starts at the bottom and aims for the top row. On each turn, a player can move their pawn or place a wall. The first player to reach their goal row wins.


## Build and run


| Command | What it does |
| --- | --- |
| `make` or `make build` | Builds `cool_quoridor` |
| `make run` | Builds and starts the game |
| `make clean` | Removes the executable |

## Controls

The game reads one key at a time. Letter keys work in uppercase and lowercase. Directions are relative to the screen for both players.

| Key | Move mode | Wall mode |
| --- | --- | --- |
| `W` / `A` / `S` / `D` | Move up / left / down / right | Move the wall preview |
| `T` / `Y` | Move diagonally up-left / up-right | — |
| `G` / `H` | Move diagonally down-left / down-right | — |
| `R` | — | Rotate the wall preview |
| `Enter` | — | Attempt to place the wall |
| `M` | Switch to wall mode | Switch to move mode |
| `Q` | Quit | Quit |

`1` and `2` mark the pawns, `&` marks the wall preview, and `#` marks placed walls. 

## TODOs

1. Add colors to the pawns and walls.
2. Supported in Windows and MacOS.
3. Choose player name before the game.
4. Play Again and Quit option after match.
5. ASCII/ANSI art for winner.


