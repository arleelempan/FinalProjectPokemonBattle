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
