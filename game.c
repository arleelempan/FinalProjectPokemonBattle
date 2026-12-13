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

/* reads one integer from the keyboard, returns -1 if it is not a number */
int readInt(void)
{
    char line[100];
    int value;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Input ended, exiting.\n");
        exit(1);
    }
    if (sscanf(line, "%d", &value) != 1) {
        return -1;
    }
    return value;
}

/* adds a piece of text to the round summary without passing 200 chars */
void addToSummary(char *summary, char *text)
{
    int needed = strlen(summary) + strlen(text) + 3;

    if (needed >= 200) {
        return;
    }
    if (summary[0] != '\0') {
        strcat(summary, " | ");
    }
    strcat(summary, text);
}

/* multiplier of an attacking type against one defending type */
float getEffect(Type *attackType, Type *defendType)
{
    int i;

    for (i = 0; i < 19; i++) {
        if (strcmp(attackType->effects[i].defName, defendType->name) == 0) {
            return attackType->effects[i].multiplier;
        }
    }
    return 1;
}

/* how many Pokemons of the player are still alive (not counting skipIndex) */
int countAlive(Player *player, int skipIndex)
{
    int i, count = 0;

    for (i = 1; i <= 6; i++) {
        if (i != skipIndex && player->Pokemons[i - 1].currentHP > 0) {
            count++;
        }
    }
    return count;
}

/* after a faint, currentIndex goes to the next alive Pokemon.
   returns 1 if one is found, 0 if the player has no Pokemon left */
int nextAlive(Player *player)
{
    int i, index;

    index = player->currentIndex;
    for (i = 0; i < 6; i++) {
        index++;
        if (index > 6) {
            index = 1;
        }
        if (player->Pokemons[index - 1].currentHP > 0) {
            player->currentIndex = index;
            return 1;
        }
    }
    return 0;
}

int chooseAction(Player *player)
{
    int choice;

    while (1) {
        printf("%s, choose your move:\n", player->name);
        printf("1 - Attack\n2 - Change Pokemon\n3 - Move\n");
        choice = readInt();

        if (choice == 2 && countAlive(player, player->currentIndex) == 0) {
            printf("You have no other Pokemon to switch!\n");
        } else if (choice >= 1 && choice <= 3) {
            return choice;
        } else {
            printf("Invalid choice, try again.\n");
        }
    }
}

int chooseMove(Player *player)
{
    Pokemon *p = &player->Pokemons[player->currentIndex - 1];
    int i, choice;

    printf("%s, moves of %s:\n", player->name, p->name);
    for (i = 0; i < 4; i++) {
        printf("%d - %s (range %d)    ", i + 1, p->moves[i].name, p->moves[i].range);
        if (i % 2 == 1) {
            printf("\n");
        }
    }

    while (1) {
        printf("Please select a move: ");
        choice = readInt();
        if (choice >= 1 && choice <= 4) {
            return choice;
        }
        printf("Invalid move, try again.\n");
    }
}

int chooseSwitch(Player *player)
{
    int i, choice;

    printf("%s, available Pokemons:\n", player->name);
    for (i = 1; i <= 6; i++) {
        if (i != player->currentIndex && player->Pokemons[i - 1].currentHP > 0) {
            printf("%d - %s (HP %d/%d)\n", i, player->Pokemons[i - 1].name,
                   player->Pokemons[i - 1].currentHP, player->Pokemons[i - 1].maxHP);
        }
    }

    while (1) {
        printf("Please select a Pokemon to switch: ");
        choice = readInt();
        if (choice >= 1 && choice <= 6 && choice != player->currentIndex
            && player->Pokemons[choice - 1].currentHP > 0) {
            return choice;
        }
        printf("Invalid Pokemon, try again.\n");
    }
}

Position chooseTarget(Player *player, Player *opponent)
{
    char line[100];
    Position target;
    int distance;

    while (1) {
        printf("%s, please enter target x and y: ", player->name);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("Input ended, exiting.\n");
            exit(1);
        }

        if (sscanf(line, "%d %d", &target.x, &target.y) == 2) {
            distance = calculateDistance(player->position, target);

            if (target.x >= 0 && target.x < BOARD_SIZE && target.y >= 0 && target.y < BOARD_SIZE
                && !(target.x == opponent->position.x && target.y == opponent->position.y)
                && distance >= 1 && distance <= 3) {
                return target;
            }
        }
        printf("Invalid cell! It must be on the board, empty and 1-3 steps away.\n");
    }
}

void applyDamage(Player *attacker, Player *defender, int moveNumber, char *summary)
{
    Pokemon *atkPokemon = &attacker->Pokemons[attacker->currentIndex - 1];
    Pokemon *defPokemon = &defender->Pokemons[defender->currentIndex - 1];
    Move *move = &atkPokemon->moves[moveNumber - 1];
    char text[150];
    int distance, attack, defense, damage;
    float effect1, effect2, stab;

    distance = calculateDistance(attacker->position, defender->position);
    if (distance > move->range) {
        printf("%s is out of range! (distance %d, range %d)\n", move->name, distance, move->range);
        sprintf(text, "%s used %s but missed", atkPokemon->name, move->name);
        addToSummary(summary, text);
        return;
    }

    /* physical uses attack/defense, special uses spAtk/spDef */
    if (move->category == PHYSICAL) {
        attack = atkPokemon->attack;
        defense = defPokemon->defense;
    } else {
        attack = atkPokemon->spAtk;
        defense = defPokemon->spDef;
    }

    effect1 = getEffect(&move->type, &defPokemon->types[0]);
    effect2 = getEffect(&move->type, &defPokemon->types[1]);

    stab = 1;
    if (strcmp(move->type.name, atkPokemon->types[0].name) == 0
        || strcmp(move->type.name, atkPokemon->types[1].name) == 0) {
        stab = 1.5;
    }

    damage = (int)(move->power * attack / defense * effect1 * effect2 * stab);
    defPokemon->currentHP = defPokemon->currentHP - damage;

    printf("%s used %s! %s took %d damage.\n", atkPokemon->name, move->name, defPokemon->name, damage);
    sprintf(text, "%s used %s (%d damage)", atkPokemon->name, move->name, damage);
    addToSummary(summary, text);

    if (defPokemon->currentHP <= 0) {
        defPokemon->currentHP = 0;
        printf("%s fainted!\n", defPokemon->name);
        sprintf(text, "%s fainted", defPokemon->name);
        addToSummary(summary, text);

        if (nextAlive(defender) == 1) {
            printf("%s sends out %s!\n", defender->name,
                   defender->Pokemons[defender->currentIndex - 1].name);
        }
    }
}

void playRound(Player *Player1, Player *Player2, RoundLog *roundLog, int roundNumber)
{
    Player *first, *second;
    int action1, action2, firstAction, secondAction;
    int move1 = 0, move2 = 0, firstMove, secondMove;
    int switch1 = 0, switch2 = 0;
    int secondIndexBefore;
    Position target1, target2, firstTarget, secondTarget;
    char text[150];

    roundLog->summary[0] = '\0';
    target1 = Player1->position;
    target2 = Player2->position;

    printf("\n========== ROUND %d ==========\n", roundNumber);
    printBoard(Player1, Player2);

    /* both players choose what to do */
    action1 = chooseAction(Player1);
    action2 = chooseAction(Player2);

    /* then the details of their choices */
    if (action1 == 1) {
        move1 = chooseMove(Player1);
    } else if (action1 == 2) {
        switch1 = chooseSwitch(Player1);
    } else {
        target1 = chooseTarget(Player1, Player2);
    }

    if (action2 == 1) {
        move2 = chooseMove(Player2);
    } else if (action2 == 2) {
        switch2 = chooseSwitch(Player2);
    } else {
        target2 = chooseTarget(Player2, Player1);
    }

    printf("\n");

    /* 1. switches */
    if (action1 == 2) {
        Player1->currentIndex = switch1;
        printf("%s switched to %s.\n", Player1->name, Player1->Pokemons[switch1 - 1].name);
        sprintf(text, "%s switched to %s", Player1->name, Player1->Pokemons[switch1 - 1].name);
        addToSummary(roundLog->summary, text);
    }
    if (action2 == 2) {
        Player2->currentIndex = switch2;
        printf("%s switched to %s.\n", Player2->name, Player2->Pokemons[switch2 - 1].name);
        sprintf(text, "%s switched to %s", Player2->name, Player2->Pokemons[switch2 - 1].name);
        addToSummary(roundLog->summary, text);
    }

    /* find the faster Pokemon (Player1 goes first if speeds are equal) */
    if (Player1->Pokemons[Player1->currentIndex - 1].speed >= Player2->Pokemons[Player2->currentIndex - 1].speed) {
        first = Player1;
        second = Player2;
        firstAction = action1;
        secondAction = action2;
        firstMove = move1;
        secondMove = move2;
        firstTarget = target1;
        secondTarget = target2;
    } else {
        first = Player2;
        second = Player1;
        firstAction = action2;
        secondAction = action1;
        firstMove = move2;
        secondMove = move1;
        firstTarget = target2;
        secondTarget = target1;
    }

    /* 2. movements, faster one first */
    if (firstAction == 3) {
        first->position = firstTarget;
        printf("%s moved to (%d,%d).\n", first->Pokemons[first->currentIndex - 1].name, firstTarget.x, firstTarget.y);
        sprintf(text, "%s moved to (%d,%d)", first->Pokemons[first->currentIndex - 1].name, firstTarget.x, firstTarget.y);
        addToSummary(roundLog->summary, text);
    }
    if (secondAction == 3) {
        if (secondTarget.x == first->position.x && secondTarget.y == first->position.y) {
            printf("%s could not move, the cell is taken!\n", second->Pokemons[second->currentIndex - 1].name);
            sprintf(text, "%s move cancelled", second->Pokemons[second->currentIndex - 1].name);
        } else {
            second->position = secondTarget;
            printf("%s moved to (%d,%d).\n", second->Pokemons[second->currentIndex - 1].name, secondTarget.x, secondTarget.y);
            sprintf(text, "%s moved to (%d,%d)", second->Pokemons[second->currentIndex - 1].name, secondTarget.x, secondTarget.y);
        }
        addToSummary(roundLog->summary, text);
    }

    /* 3. attacks, faster one first */
    secondIndexBefore = second->currentIndex;
    if (firstAction == 1) {
        applyDamage(first, second, firstMove, roundLog->summary);
    }
    /* second Pokemon can attack only if it did not faint */
    if (secondAction == 1 && second->currentIndex == secondIndexBefore
        && second->Pokemons[second->currentIndex - 1].currentHP > 0) {
        applyDamage(second, first, secondMove, roundLog->summary);
    }

    roundLog->roundNumber = roundNumber;
}

void game(Player *Player1, Player *Player2)
{
    RoundLog *history = NULL;
    RoundLog *temp;
    int roundCount = 0;
    int i;

    /* game goes on while both players have an alive Pokemon */
    while (countAlive(Player1, 0) > 0 && countAlive(Player2, 0) > 0) {
        /* make the history array one element bigger */
        temp = (RoundLog *)realloc(history, (roundCount + 1) * sizeof(RoundLog));
        if (temp == NULL) {
            printf("Error: not enough memory for battle history!\n");
            free(history);
            exit(1);
        }
        history = temp;

        playRound(Player1, Player2, &history[roundCount], roundCount + 1);
        roundCount++;
    }

    printf("\n========== GAME OVER ==========\n");
    if (countAlive(Player1, 0) > 0) {
        printf("Winner: %s!\n", Player1->name);
    } else {
        printf("Winner: %s!\n", Player2->name);
    }

    printf("\n---------- Battle History ----------\n");
    for (i = 0; i < roundCount; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);
}
