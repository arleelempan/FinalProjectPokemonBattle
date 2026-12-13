#include <stdio.h>
#include <stdlib.h>
#include "pokemon.h"

int main(void)
{
    Type Types[TYPE_COUNT];
    Move *Moves = NULL;
    int moveCount = 0;

    initializeTypes(Types);
    initializeMoves(&Moves, &moveCount, Types);

    free(Moves);
    return 0;
}
