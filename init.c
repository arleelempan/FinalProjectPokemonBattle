#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "pokemon.h"

/* returns index of the type with this name in Types, -1 if not found */
int findType(Type *Types, char *name)
{
    int i;
    for (i = 0; i < TYPE_COUNT; i++) {
        if (strcmp(Types[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void initializeTypes(Type *Types)
{
    FILE *fp;
    int i, j;

    fp = fopen("types.txt", "r");
    if (fp == NULL) {
        printf("Error: types.txt could not be opened!\n");
        exit(1);
    }

    for (i = 0; i < TYPE_COUNT; i++) {
        /* first line of the block: attacker name */
        if (fscanf(fp, "%s", Types[i].name) != 1) {
            printf("Error: types.txt has wrong format!\n");
            fclose(fp);
            exit(1);
        }

        /* next 18 lines: defender name and multiplier */
        for (j = 0; j < TYPE_COUNT; j++) {
            if (fscanf(fp, "%s %f", Types[i].effects[j].defName, &Types[i].effects[j].multiplier) != 2) {
                printf("Error: types.txt has wrong format!\n");
                fclose(fp);
                exit(1);
            }
            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }

        /* last element is for Pokemons with no second type */
        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1;
    }

    fclose(fp);
}

/* counts the non-empty lines of a file, then goes back to the beginning */
int countLines(FILE *fp)
{
    char line[200];
    int count = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] != '\n' && line[0] != '\r') {
            count++;
        }
    }
    rewind(fp);
    return count;
}

void initializeMoves(Move **Moves, int *moveCount, Type *Types)
{
    FILE *fp;
    int i, typeIndex;
    char typeName[20];
    char categoryName[20];

    fp = fopen("moves.txt", "r");
    if (fp == NULL) {
        printf("Error: moves.txt could not be opened!\n");
        exit(1);
    }

    *moveCount = countLines(fp);

    *Moves = (Move *)malloc(*moveCount * sizeof(Move));
    if (*Moves == NULL) {
        printf("Error: not enough memory for Moves!\n");
        fclose(fp);
        exit(1);
    }

    for (i = 0; i < *moveCount; i++) {
        if (fscanf(fp, "%s %s %s %f", (*Moves)[i].name, typeName, categoryName, &(*Moves)[i].power) != 4) {
            printf("Error: moves.txt has wrong format!\n");
            fclose(fp);
            free(*Moves);
            exit(1);
        }

        typeIndex = findType(Types, typeName);
        if (typeIndex == -1) {
            printf("Error: unknown type %s in moves.txt\n", typeName);
            fclose(fp);
            free(*Moves);
            exit(1);
        }
        (*Moves)[i].type = Types[typeIndex];

        /* range depends on category (Table 1) */
        if (strcmp(categoryName, "Physical") == 0) {
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        } else {
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
    }

    fclose(fp);
}

/* makes the "None" type for Pokemons that have only one type */
void makeNoneType(Type *noneType, Type *Types)
{
    int j;

    strcpy(noneType->name, "None");
    for (j = 0; j < TYPE_COUNT; j++) {
        strcpy(noneType->effects[j].atkName, "None");
        strcpy(noneType->effects[j].defName, Types[j].name);
        noneType->effects[j].multiplier = 1;
    }
    strcpy(noneType->effects[18].atkName, "None");
    strcpy(noneType->effects[18].defName, "None");
    noneType->effects[18].multiplier = 1;
}

void initializePokemons(Pokemon **Pokemons, int *pokemonCount, Type *Types, Move *Moves, int moveCount)
{
    FILE *fp;
    Pokemon *p;
    Type noneType;
    char type1[20], type2[20];
    int i, j, k, index1, index2, duplicate;
    int chosen[4];

    makeNoneType(&noneType, Types);

    fp = fopen("pokemon.txt", "r");
    if (fp == NULL) {
        printf("Error: pokemon.txt could not be opened!\n");
        exit(1);
    }

    *pokemonCount = countLines(fp);

    *Pokemons = (Pokemon *)malloc(*pokemonCount * sizeof(Pokemon));
    if (*Pokemons == NULL) {
        printf("Error: not enough memory for Pokemons!\n");
        fclose(fp);
        exit(1);
    }

    for (i = 0; i < *pokemonCount; i++) {
        p = &(*Pokemons)[i];

        if (fscanf(fp, "%s %s %s %d %d %d %d %d %d", p->name, type1, type2, &p->maxHP,
                   &p->attack, &p->defense, &p->spAtk, &p->spDef, &p->speed) != 9) {
            printf("Error: pokemon.txt has wrong format!\n");
            fclose(fp);
            free(*Pokemons);
            exit(1);
        }
        p->currentHP = p->maxHP;

        index1 = findType(Types, type1);
        if (index1 == -1) {
            printf("Error: unknown type %s in pokemon.txt\n", type1);
            fclose(fp);
            free(*Pokemons);
            exit(1);
        }
        p->types[0] = Types[index1];

        /* "-" means there is no second type */
        if (strcmp(type2, "-") == 0) {
            p->types[1] = noneType;
        } else {
            index2 = findType(Types, type2);
            if (index2 == -1) {
                printf("Error: unknown type %s in pokemon.txt\n", type2);
                fclose(fp);
                free(*Pokemons);
                exit(1);
            }
            p->types[1] = Types[index2];
        }

        /* choose 4 different random moves */
        for (j = 0; j < 4; j++) {
            do {
                chosen[j] = rand() % moveCount;
                duplicate = 0;
                for (k = 0; k < j; k++) {
                    if (chosen[k] == chosen[j]) {
                        duplicate = 1;
                    }
                }
            } while (duplicate == 1);

            p->moves[j] = Moves[chosen[j]];
        }
    }

    fclose(fp);
}

/* gives 6 different random Pokemons to a player and puts it on the board */
void initializePlayer(Player *player, char *name, Pokemon *Pokemons, int pokemonCount, int x, int y)
{
    int chosen[6];
    int i, k, duplicate;

    strcpy(player->name, name);

    for (i = 0; i < 6; i++) {
        do {
            chosen[i] = rand() % pokemonCount;
            duplicate = 0;
            for (k = 0; k < i; k++) {
                if (chosen[k] == chosen[i]) {
                    duplicate = 1;
                }
            }
        } while (duplicate == 1);

        player->Pokemons[i] = Pokemons[chosen[i]];
    }

    player->currentIndex = 1;
    player->position.x = x;
    player->position.y = y;
}

void initialize(Type *Types, Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount, Player *Player1, Player *Player2)
{
    srand(time(NULL));

    initializeTypes(Types);
    initializeMoves(Moves, moveCount, Types);
    initializePokemons(Pokemons, pokemonCount, Types, *Moves, *moveCount);

    initializePlayer(Player1, "Player1", *Pokemons, *pokemonCount, 0, 4);
    initializePlayer(Player2, "Player2", *Pokemons, *pokemonCount, 9, 4);
}

/* releases the arrays allocated in initializeMoves and initializePokemons */
void freeMemory(Move *Moves, Pokemon *Pokemons)
{
    free(Moves);
    free(Pokemons);
}
