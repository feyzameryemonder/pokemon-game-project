# Pokémon Text-Based Strategy Game

A two-player, turn-based Pokémon strategy battle game implemented in C on a $10 \times 10$ board.

## Overview

Each player commands a randomly assigned team of 6 unique Pokémon, where each Pokémon has 4 unique moves. Players take turns choosing to **Attack**, **Change Pokémon**, or **Move** across the board while accounting for move ranges, Manhattan distance, Speed priority, STAB (Same-Type Attack Bonus), and type effectiveness multipliers.

## Project Structure

- `structs.h` — Struct and enum definitions (`TypeEffect`, `Type`, `Move`, `Position`, `Pokemon`, `Player`, `RoundLog`)
- `initialize.c` — File parsing (`types.txt`, `moves.txt`, `pokemon.txt`), dynamic memory allocation, and player setup
- `game.c` — Board rendering, distance calculation, turn execution, movement validation, and damage calculation
- `main.c` — Main game loop, dynamic battle history (`RoundLog`), and memory cleanup
- `types.txt`, `moves.txt`, `pokemon.txt` — Input data files

## Compilation

Compile the project using `gcc` with all warning flags enabled:

```bash
gcc -Wall -Werror -Wextra *.c -o project
```

## Execution

Run the compiled executable from the directory containing the `.txt` input files:

```bash
./project
```

*(On Windows, run `project.exe`)*

## Game Rules Summary

1. **Setup:** Player 1 starts at `(0, 4)` and Player 2 starts at `(9, 4)` with 6 unique Pokémon each.
2. **Turn Order:**
   - **Change Pokémon** actions are resolved first.
   - **Move** actions (1 to 3 Manhattan steps within the $10 \times 10$ grid) are resolved next in order of active Pokémon **Speed**.
   - **Attack** actions are resolved last in order of **Speed**, provided the opponent is within the selected move's range (`Physical`: 2, `Special`: 4).
3. **Victory:** The game ends when all 6 Pokémon of a player faint (`currentHP <= 0`), after which the winner and the full battle history are displayed.
