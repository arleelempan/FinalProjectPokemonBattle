#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
