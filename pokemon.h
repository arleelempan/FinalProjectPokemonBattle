#ifndef POKEMON_H
#define POKEMON_H

#include <stdio.h>

#define TYPE_COUNT 18
#define BOARD_SIZE 10

/* one row of the type chart: how strong atkName is against defName */
typedef struct {
    char atkName[20];
    char defName[20];
    float multiplier;
} TypeEffect;

typedef struct {
    char name[20];
    TypeEffect effects[19];   /* 18 from file + None */
} Type;

typedef enum {
    PHYSICAL,
    SPECIAL
} Category;

typedef struct {
    char name[30];
    Type type;
    Category category;
    float power;
    int range;
} Move;

typedef struct {
    int x;   /* column */
    int y;   /* row */
} Position;

typedef struct {
    char name[30];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct {
    char name[30];
    Pokemon Pokemons[6];
    int currentIndex;   /* 1..6 */
    Position position;
} Player;

typedef struct {
    int roundNumber;
    char summary[200];
} RoundLog;

/* init.c */
int findType(Type *Types, char *name);
void initializeTypes(Type *Types);
int countLines(FILE *fp);
void initializeMoves(Move **Moves, int *moveCount, Type *Types);
void makeNoneType(Type *noneType, Type *Types);
void initializePokemons(Pokemon **Pokemons, int *pokemonCount, Type *Types, Move *Moves, int moveCount);
void initializePlayer(Player *player, char *name, Pokemon *Pokemons, int pokemonCount, int x, int y);
void initialize(Type *Types, Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount, Player *Player1, Player *Player2);

/* game.c */
int calculateDistance(Position a, Position b);
void printBoard(Player *Player1, Player *Player2);

#endif
