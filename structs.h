

#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct TypeEffect {
    char atkName[30];
    char defName[30];
    float multiplier;
};

struct Type {
    char name[30];
    struct TypeEffect effects[19];
};

enum Category {
    PHYSICAL,
    SPECIAL
};

struct Move {
    char name[30];
    struct Type type;
    enum Category category;
    int power;
    int range;
};

struct Position {
    int x;
    int y;
};

struct Pokemon {
    char name[30];
    struct Type types[2];

    int maxHP;
    int currentHP;

    int attack;
    int defense;

    int spAtk;
    int spDef;

    int speed;

    struct Move moves[4];
};

struct Player {
    char name[30];
    struct Pokemon Pokemons[6];
    int currentIndex;
    struct Position position;
};

struct RoundLog {
    int roundNumber;
    char summary[200];
};

#endif


