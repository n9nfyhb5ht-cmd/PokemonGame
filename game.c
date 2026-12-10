#include "functions.h"

void applyDamage(struct Player *attacker,
                 struct Player *defender, int moveIndex)
{
    struct Pokemon *p1;
    struct Pokemon *p2;
    struct Move move;

    float attack, defense;
    float effect1 = 1.0;
    float effect2 = 1.0;
    float stab = 1.0;
    float damageValue;

    int damage;
    int distance;
    int i;

    p1 = &attacker->Pokemons[attacker->currentIndex - 1];
    p2 = &defender->Pokemons[defender->currentIndex - 1];

    move = p1->moves[moveIndex];

    distance = calculateDistance(attacker->position,
                                 defender->position);

    if (distance > move.range) {
        printf("%s is out of range! (distance %d, range %d)\n",
               move.name, distance, move.range);
        return;
    }

    if (move.category == PHYSICAL) {
        attack = p1->attack;
        defense = p2->defense;
    }
    else {
        attack = p1->spAtk;
        defense = p2->spDef;
    }

    if (defense == 0) {
        printf("Cannot divide by zero!\n");
        return;
    }

    for (i = 0; i < 19; i++) {
        if (strcmp(move.type.effects[i].defName,
                   p2->types[0].name) == 0) {
            effect1 = move.type.effects[i].multiplier;
            break;
        }
    }

    for (i = 0; i < 19; i++) {
        if (strcmp(move.type.effects[i].defName,
                   p2->types[1].name) == 0) {
            effect2 = move.type.effects[i].multiplier;
            break;
        }
    }

    if (strcmp(move.type.name, p1->types[0].name) == 0 ||
        strcmp(move.type.name, p1->types[1].name) == 0) {
        stab = 1.5;
    }

    damageValue = move.power * (attack / defense) *
                  effect1 * effect2 * stab;

    damage = (int)damageValue;

    p2->currentHP = p2->currentHP - damage;

    printf("%s used %s!\n", p1->name, move.name);
    printf("Damage: %d\n", damage);

    if (p2->currentHP <= 0) {

        p2->currentHP = 0;

        printf("%s fainted!\n", p2->name);

        for (i = 0; i < 6; i++) {
            if (defender->Pokemons[i].currentHP > 0) {
                defender->currentIndex = i + 1;

                printf("%s sends out %s!\n",
                       defender->name,
                       defender->Pokemons[i].name);
                break;
            }
        }
    }
}


void playRound(struct Player *Player1, struct Player *Player2,
           int roundNumber, struct RoundLog *log)
{
    int action1, action2;
    int move1 = 0, move2 = 0;
    int pokemon1 = 0, pokemon2 = 0;
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    int i, distance;
    int oldIndex1, oldIndex2;

    struct Pokemon *p1;
    struct Pokemon *p2;
    struct Position target;

    char actionText1[80] = "";
    char actionText2[80] = "";

    printBoard(*Player1, *Player2);

    p1 = &Player1->Pokemons[Player1->currentIndex - 1];
    p2 = &Player2->Pokemons[Player2->currentIndex - 1];

    printf("\n%s: 1-Attack  2-Change Pokemon  3-Move\n",
           Player1->name);
    scanf("%d", &action1);

    printf("%s: 1-Attack  2-Change Pokemon  3-Move\n",
           Player2->name);
    scanf("%d", &action2);

    while (action1 < 1 || action1 > 3) {
        printf("Choose 1, 2 or 3: ");
        scanf("%d", &action1);
    }

    while (action2 < 1 || action2 > 3) {
        printf("Choose 1, 2 or 3: ");
        scanf("%d", &action2);
    }

    /* Player 1 action */

    if (action1 == 1) {
        for (i = 0; i < 4; i++) {
            printf("%d - %s (range %d)\n",
                   i + 1, p1->moves[i].name,
                   p1->moves[i].range);
        }

        printf("Choose a move: ");
        scanf("%d", &move1);

        while (move1 < 1 || move1 > 4) {
            printf("Choose 1, 2, 3 or 4: ");
            scanf("%d", &move1);
        }

        move1--;
        sprintf(actionText1, "attacks with %s", p1->moves[move1].name);
    }

    if (action1 == 2) {
        for (i = 0; i < 6; i++) {
            if (Player1->Pokemons[i].currentHP > 0) {
                printf("%d - %s HP: %d\n",
                       i + 1, Player1->Pokemons[i].name,
                       Player1->Pokemons[i].currentHP);
            }
        }

        printf("Choose Pokemon: ");
        scanf("%d", &pokemon1);

        while (pokemon1 < 1 || pokemon1 > 6 ||
               Player1->Pokemons[pokemon1 - 1].currentHP <= 0 ||
               pokemon1 == Player1->currentIndex) {
            printf("Choose an available Pokemon: ");
            scanf("%d", &pokemon1);
        }

        sprintf(actionText1, "changes Pokemon to %s",
                Player1->Pokemons[pokemon1 - 1].name);
    }

    if (action1 == 3) {
        do {
            printf("Enter x and y: ");
            scanf("%d %d", &x1, &y1);

            target.x = x1;
            target.y = y1;

            distance = calculateDistance(Player1->position, target);

        } while (x1 < 0 || x1 > 9 || y1 < 0 || y1 > 9 ||
                 (x1 == Player2->position.x &&
                  y1 == Player2->position.y) ||
                 distance < 1 || distance > 3);

        sprintf(actionText1, "moves to (%d,%d)", x1, y1);
    }

    /* Player 2 action */

    if (action2 == 1) {
        for (i = 0; i < 4; i++) {
            printf("%d - %s (range %d)\n",
                   i + 1, p2->moves[i].name,
                   p2->moves[i].range);
        }

        printf("Choose a move: ");
        scanf("%d", &move2);

        while (move2 < 1 || move2 > 4) {
            printf("Choose 1, 2, 3 or 4: ");
            scanf("%d", &move2);
        }

        move2--;
        sprintf(actionText2, "attacks with %s", p2->moves[move2].name);
    }

    if (action2 == 2) {
        for (i = 0; i < 6; i++) {
            if (Player2->Pokemons[i].currentHP > 0) {
                printf("%d - %s HP: %d\n",
                       i + 1, Player2->Pokemons[i].name,
                       Player2->Pokemons[i].currentHP);
            }
        }

        printf("Choose Pokemon: ");
        scanf("%d", &pokemon2);

        while (pokemon2 < 1 || pokemon2 > 6 ||
               Player2->Pokemons[pokemon2 - 1].currentHP <= 0 ||
               pokemon2 == Player2->currentIndex) {
            printf("Choose an available Pokemon: ");
            scanf("%d", &pokemon2);
        }

        sprintf(actionText2, "changes Pokemon to %s",
                Player2->Pokemons[pokemon2 - 1].name);
    }

    if (action2 == 3) {
        do {
            printf("Enter x and y: ");
            scanf("%d %d", &x2, &y2);

            target.x = x2;
            target.y = y2;

            distance = calculateDistance(Player2->position, target);

        } while (x2 < 0 || x2 > 9 || y2 < 0 || y2 > 9 ||
                 (x2 == Player1->position.x &&
                  y2 == Player1->position.y) ||
                 distance < 1 || distance > 3);

        sprintf(actionText2, "moves to (%d,%d)", x2, y2);
    }

    /* Change Pokemon */

    if (action1 == 2) {
        Player1->currentIndex = pokemon1;
    }

    if (action2 == 2) {
        Player2->currentIndex = pokemon2;
    }

    p1 = &Player1->Pokemons[Player1->currentIndex - 1];
    p2 = &Player2->Pokemons[Player2->currentIndex - 1];

    /* Movement */

    if (action1 == 3 && action2 == 3) {

        if (p1->speed >= p2->speed) {

            Player1->position.x = x1;
            Player1->position.y = y1;

            if (x2 != Player1->position.x ||
                y2 != Player1->position.y) {
                Player2->position.x = x2;
                Player2->position.y = y2;
            }
            else {
                printf("Player 2 movement cancelled!\n");
                strcat(actionText2, " (movement cancelled)");
            }
        }
        else {

            Player2->position.x = x2;
            Player2->position.y = y2;

            if (x1 != Player2->position.x ||
                y1 != Player2->position.y) {
                Player1->position.x = x1;
                Player1->position.y = y1;
            }
            else {
                printf("Player 1 movement cancelled!\n");
                strcat(actionText1, " (movement cancelled)");
            }
        }
    }
    else {
        if (action1 == 3) {
            Player1->position.x = x1;
            Player1->position.y = y1;
        }

        if (action2 == 3) {
            Player2->position.x = x2;
            Player2->position.y = y2;
        }
    }

    oldIndex1 = Player1->currentIndex;
    oldIndex2 = Player2->currentIndex;

    p1 = &Player1->Pokemons[oldIndex1 - 1];
    p2 = &Player2->Pokemons[oldIndex2 - 1];

    /* Attacks */

    if (action1 == 1 && action2 == 1) {

        if (p1->speed >= p2->speed) {

            applyDamage(Player1, Player2, move1);

            if (Player2->Pokemons[oldIndex2 - 1].currentHP > 0) {
                applyDamage(Player2, Player1, move2);
            }
        }
        else {

            applyDamage(Player2, Player1, move2);

            if (Player1->Pokemons[oldIndex1 - 1].currentHP > 0) {
                applyDamage(Player1, Player2, move1);
            }
        }
    }
    else if (action1 == 1) {
        applyDamage(Player1, Player2, move1);
    }
    else if (action2 == 1) {
        applyDamage(Player2, Player1, move2);
    }

    log->roundNumber = roundNumber;

    snprintf(log->summary, sizeof(log->summary),
             "Player 1 %s; Player 2 %s",
             actionText1, actionText2);

    printf("\nRound %d finished!\n", roundNumber);
}


void game(struct Player *Player1, struct Player *Player2)
{
    struct RoundLog *history = NULL;
    struct RoundLog *temp;

    int roundNumber = 1;
    int i;
    int alive1, alive2;

    while (1) {

        alive1 = 0;
        alive2 = 0;

        for (i = 0; i < 6; i++) {
            if (Player1->Pokemons[i].currentHP > 0) {
                alive1++;
            }

            if (Player2->Pokemons[i].currentHP > 0) {
                alive2++;
            }
        }

        if (alive1 == 0 || alive2 == 0) {
            break;
        }

        temp = realloc(history,
                       roundNumber * sizeof(struct RoundLog));

        if (temp == NULL) {
            printf("Memory error\n");
            free(history);
            exit(1);
        }

        history = temp;

        playRound(Player1, Player2, roundNumber,
              &history[roundNumber - 1]);

        roundNumber++;
    }

    if (alive1 == 0) {
        printf("\nPlayer 2 wins!\n");
    }
    else {
        printf("\nPlayer 1 wins!\n");
    }

    printf("\nBattle History:\n");

    for (i = 0; i < roundNumber - 1; i++) {
        printf("%d: %s\n",
               history[i].roundNumber,
               history[i].summary);
    }

    free(history);
}


void freeMemory(struct Move *Moves, struct Pokemon *Pokemons)
{
    free(Moves);
    free(Pokemons);
}