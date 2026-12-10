
#include "functions.h"

int main()
{
    struct Type Types[18];

    struct Move *Moves;
    int moveCount;

    struct Pokemon *Pokemons;
    int pokemonCount;

    struct Player Player1;
    struct Player Player2;

    initialize(Types, &Moves, &moveCount,
               &Pokemons, &pokemonCount,
               &Player1, &Player2);

    game(&Player1, &Player2);

    freeMemory(Moves, Pokemons);

    return 0;
}