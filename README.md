# FinalProjectPokemonBattle
It is final project for Computer Prograrmming III in 1/2026-2027

# FinalProjectPokemonBattle

Computer Programming III Final Project - Ali - 2026-2027

A text based Pokemon battle on a 10x10 board, written in C.

## Files
- `main.c` - creates the variables and calls initialize, game and freeMemory
- `pokemon.h` - struct definitions and function prototypes
- `init.c` - reading the input files, creating players, freeing memory
- `game.c` - board, distance, rounds, damage and the game loop
- `types.txt`, `moves.txt`, `pokemon.txt` - input files

## Compile
```
gcc -Wall -Werror -Wextra *.c -o project
```

## Run
```
./project
```
The input files must be in the same folder as the program.

## How to play
Every round both players choose: 1 - Attack, 2 - Change Pokemon, 3 - Move.
A move can only hit if the distance is not bigger than its range
(Physical = 2, Special = 4). The game ends when one player has no Pokemon left.

Note: the round function is named `playRound` because `round` is already a
built-in function in C (math.h) and gcc gives an error with -Werror.
