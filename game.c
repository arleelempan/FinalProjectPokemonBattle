#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

/* Manhattan distance: |x1 - x2| + |y1 - y2| */
int calculateDistance(Position a, Position b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;

    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

void printBoard(Player *Player1, Player *Player2)
{
    char board[BOARD_SIZE][BOARD_SIZE];
    Pokemon *p1, *p2;
    int i, j;

    /* empty board */
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '.';
        }
    }

    /* first index is the row (y), second is the column (x) */
    board[Player1->position.y][Player1->position.x] = '1';
    board[Player2->position.y][Player2->position.x] = '2';

    printf("\n  ");
    for (j = 0; j < BOARD_SIZE; j++) {
        printf(" %d", j);
    }
    printf("\n");

    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d  ", i);
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    p1 = &Player1->Pokemons[Player1->currentIndex - 1];
    p2 = &Player2->Pokemons[Player2->currentIndex - 1];

    printf("\n1: %-12s HP %d/%d  (%d,%d)\n", p1->name, p1->currentHP, p1->maxHP,
           Player1->position.x, Player1->position.y);
    printf("2: %-12s HP %d/%d  (%d,%d)\n", p2->name, p2->currentHP, p2->maxHP,
           Player2->position.x, Player2->position.y);
    printf("Distance: %d\n\n", calculateDistance(Player1->position, Player2->position));
}
