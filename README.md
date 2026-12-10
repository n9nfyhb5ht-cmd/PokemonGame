Pokemon Game

About the Project

This is my Programming III final project. I made a Pokemon battle game using C.

The game has two players, and each player has 6 Pokemon. Players can attack each other, move around the board, or change their Pokemon during the game.

How to Play

* The game starts with two players on a 10x10 board.
* Each player can choose to attack, move, or change Pokemon.
* Each Pokemon has its own HP, stats, type, and moves.
* The game calculates the damage after an attack.
* The game continues until one player loses all their Pokemon.

Project Files

* main.c: Starts the game.
* structs.h: Contains the structures used in the project.
* functions.h: Contains the function declarations.
* initialize.c: Loads the data and initializes the players.
* game.c: Contains the main game functions.
* types.txt: Contains Pokemon types.
* moves.txt: Contains Pokemon moves.
* pokemon.txt: Contains Pokemon information.

How to Run

First, compile the project:

gcc -Wall -Werror -Wextra *.c -o project

Then run it:

./project

