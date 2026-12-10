
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structs.h"

void initializeTypes(struct Type Types[18]);

void initializeMoves(struct Move **Moves, int *moveCount,
                     struct Type Types[18]);

void initializePokemons(struct Pokemon **Pokemons, int *pokemonCount,
                        struct Type Types[18],
                        struct Move Moves[], int moveCount);

void initialize(struct Type Types[18],
                struct Move **Moves, int *moveCount,
                struct Pokemon **Pokemons, int *pokemonCount,
                struct Player *Player1, struct Player *Player2);

int calculateDistance(struct Position p1, struct Position p2);

void printBoard(struct Player Player1, struct Player Player2);

void applyDamage(struct Player *attacker,
                 struct Player *defender, int moveIndex);

void playRound(struct Player *Player1, struct Player *Player2,
           int roundNumber, struct RoundLog *log);

void game(struct Player *Player1, struct Player *Player2);

void freeMemory(struct Move *Moves, struct Pokemon *Pokemons);

#endif









