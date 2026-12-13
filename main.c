#include <stdio.h>
#include <stdlib.h>
#include "pokemon.h"

int main(void)
{
    Type Types[TYPE_COUNT];
    Move *Moves = NULL;
    int moveCount = 0;
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;
    Player Player1;
    Player Player2;

    initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount, &Player1, &Player2);
    printBoard(&Player1, &Player2);

    free(Moves);
    free(Pokemons);
    return 0;
}
