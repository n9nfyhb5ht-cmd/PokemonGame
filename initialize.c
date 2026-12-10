

#include "functions.h"

void initializeTypes(struct Type Types[18])
{
    FILE *fp;
    int i, j;

    fp = fopen("types.txt", "r");

    if (fp == NULL) {
        printf("Cannot open types.txt\n");
        exit(1);
    }

    for (i = 0; i < 18; i++) {

        if (fscanf(fp, "%29s", Types[i].name) != 1) {
            printf("Error reading types.txt\n");
            fclose(fp);
            exit(1);
        }

        for (j = 0; j < 18; j++) {

            if (fscanf(fp, "%29s %f",
                       Types[i].effects[j].defName,
                       &Types[i].effects[j].multiplier) != 2) {
                printf("Error reading type effects\n");
                fclose(fp);
                exit(1);
            }

            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }

        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1.0;
    }

    fclose(fp);
}


void initializeMoves(struct Move **Moves, int *moveCount,
                     struct Type Types[18])
{
    FILE *fp;
    float powerValue;
    char line[200];
    char typeName[30];
    char category[20];
    int i, j, found;

    fp = fopen("moves.txt", "r");

    if (fp == NULL) {
        printf("Cannot open moves.txt\n");
        exit(1);
    }

    *moveCount = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        (*moveCount)++;
    }

    rewind(fp);

    if (*moveCount < 4) {
        printf("Not enough moves\n");
        fclose(fp);
        exit(1);
    }

    *Moves = malloc(*moveCount * sizeof(struct Move));

    if (*Moves == NULL) {
        printf("Memory error\n");
        fclose(fp);
        exit(1);
    }

    for (i = 0; i < *moveCount; i++) {

        if (fscanf(fp, "%29s %29s %19s %f",
           (*Moves)[i].name,
           typeName,
           category,
           &powerValue) != 4) {
        
            printf("Error reading moves.txt\n");
            fclose(fp);
            exit(1);
        }
       
        (*Moves)[i].power = (int)powerValue;
        found = 0;

        for (j = 0; j < 18; j++) {
            if (strcmp(typeName, Types[j].name) == 0) {
                (*Moves)[i].type = Types[j];
                found = 1;
                break;
            }
        }

        if (found == 0) {
            printf("Unknown move type: %s\n", typeName);
            fclose(fp);
            exit(1);
        }

        if (strcmp(category, "Physical") == 0) {
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        }
        else if (strcmp(category, "Special") == 0) {
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
        else {
            printf("Unknown move category\n");
            fclose(fp);
            exit(1);
        }
    }

    fclose(fp);
}


void initializePokemons(struct Pokemon **Pokemons, int *pokemonCount,
                        struct Type Types[18],
                        struct Move Moves[], int moveCount)
{
    FILE *fp;
    char line[200];
    char type1[30], type2[30];
    int i, j, k;
    int randomIndex, duplicate, found;

    fp = fopen("pokemon.txt", "r");

    if (fp == NULL) {
        printf("Cannot open pokemon.txt\n");
        exit(1);
    }

    *pokemonCount = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        (*pokemonCount)++;
    }

    rewind(fp);

    if (*pokemonCount < 6 || moveCount < 4) {
        printf("Not enough Pokemon or moves\n");
        fclose(fp);
        exit(1);
    }

    *Pokemons = malloc(*pokemonCount * sizeof(struct Pokemon));

    if (*Pokemons == NULL) {
        printf("Memory error\n");
        fclose(fp);
        exit(1);
    }

    for (i = 0; i < *pokemonCount; i++) {

        if (fscanf(fp, "%29s %29s %29s %d %d %d %d %d %d",
                   (*Pokemons)[i].name,
                   type1, type2,
                   &(*Pokemons)[i].maxHP,
                   &(*Pokemons)[i].attack,
                   &(*Pokemons)[i].defense,
                   &(*Pokemons)[i].spAtk,
                   &(*Pokemons)[i].spDef,
                   &(*Pokemons)[i].speed) != 9) {
            printf("Error reading pokemon.txt\n");
            fclose(fp);
            exit(1);
        }

        (*Pokemons)[i].currentHP = (*Pokemons)[i].maxHP;

        found = 0;

        for (j = 0; j < 18; j++) {
            if (strcmp(type1, Types[j].name) == 0) {
                (*Pokemons)[i].types[0] = Types[j];
                found = 1;
                break;
            }
        }

        if (found == 0) {
            printf("Unknown Pokemon type: %s\n", type1);
            fclose(fp);
            exit(1);
        }

        if (strcmp(type2, "-") == 0) {

            strcpy((*Pokemons)[i].types[1].name, "None");

            for (j = 0; j < 19; j++) {
                strcpy((*Pokemons)[i].types[1].effects[j].atkName,
                       "None");
                strcpy((*Pokemons)[i].types[1].effects[j].defName,
                       "None");
                (*Pokemons)[i].types[1].effects[j].multiplier = 1.0;
            }
        }
        else {
            found = 0;

            for (j = 0; j < 18; j++) {
                if (strcmp(type2, Types[j].name) == 0) {
                    (*Pokemons)[i].types[1] = Types[j];
                    found = 1;
                    break;
                }
            }

            if (found == 0) {
                printf("Unknown Pokemon type: %s\n", type2);
                fclose(fp);
                exit(1);
            }
        }

        for (j = 0; j < 4; j++) {

            do {
                duplicate = 0;
                randomIndex = rand() % moveCount;

                for (k = 0; k < j; k++) {
                    if (strcmp((*Pokemons)[i].moves[k].name,
                               Moves[randomIndex].name) == 0) {
                        duplicate = 1;
                    }
                }

            } while (duplicate == 1);

            (*Pokemons)[i].moves[j] = Moves[randomIndex];
        }
    }

    fclose(fp);
}


void initialize(struct Type Types[18],
                struct Move **Moves, int *moveCount,
                struct Pokemon **Pokemons, int *pokemonCount,
                struct Player *Player1, struct Player *Player2)
{
    int i, j;
    int randomIndex, duplicate;

    srand(time(NULL));

    initializeTypes(Types);

    initializeMoves(Moves, moveCount, Types);

    initializePokemons(Pokemons, pokemonCount,
                       Types, *Moves, *moveCount);

    strcpy(Player1->name, "Player 1");
    strcpy(Player2->name, "Player 2");

    for (i = 0; i < 6; i++) {

        do {
            duplicate = 0;
            randomIndex = rand() % *pokemonCount;

            for (j = 0; j < i; j++) {
                if (strcmp(Player1->Pokemons[j].name,
                           (*Pokemons)[randomIndex].name) == 0) {
                    duplicate = 1;
                }
            }

        } while (duplicate == 1);

        Player1->Pokemons[i] = (*Pokemons)[randomIndex];
    }

    for (i = 0; i < 6; i++) {

        do {
            duplicate = 0;
            randomIndex = rand() % *pokemonCount;

            for (j = 0; j < i; j++) {
                if (strcmp(Player2->Pokemons[j].name,
                           (*Pokemons)[randomIndex].name) == 0) {
                    duplicate = 1;
                }
            }

        } while (duplicate == 1);

        Player2->Pokemons[i] = (*Pokemons)[randomIndex];
    }

    Player1->currentIndex = 1;
    Player2->currentIndex = 1;

    Player1->position.x = 0;
    Player1->position.y = 4;

    Player2->position.x = 9;
    Player2->position.y = 4;
}


int calculateDistance(struct Position p1, struct Position p2)
{
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}


void printBoard(struct Player Player1, struct Player Player2)
{
    char board[10][10];
    int i, j;
    int distance;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            board[i][j] = '.';
        }
    }

    board[Player1.position.y][Player1.position.x] = '1';
    board[Player2.position.y][Player2.position.x] = '2';

    printf("\n   ");

    for (i = 0; i < 10; i++) {
        printf("%d ", i);
    }

    printf("\n");

    for (i = 0; i < 10; i++) {
        printf("%d  ", i);

        for (j = 0; j < 10; j++) {
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }

    printf("\n1: %s HP %d/%d (%d,%d)\n",
           Player1.Pokemons[Player1.currentIndex - 1].name,
           Player1.Pokemons[Player1.currentIndex - 1].currentHP,
           Player1.Pokemons[Player1.currentIndex - 1].maxHP,
           Player1.position.x, Player1.position.y);

    printf("2: %s HP %d/%d (%d,%d)\n",
           Player2.Pokemons[Player2.currentIndex - 1].name,
           Player2.Pokemons[Player2.currentIndex - 1].currentHP,
           Player2.Pokemons[Player2.currentIndex - 1].maxHP,
           Player2.position.x, Player2.position.y);

    distance = calculateDistance(Player1.position, Player2.position);

    printf("Distance: %d\n", distance);
}