
Student Name:HAO SUN
Student Number: 300226096

Student Name: MOR FALL SYLLA  
Student Number: 300218857

Course Code: CSI2372A


------------------------------
Project Description
------------------------------
This project is a C++ implementation of the board game *Memoarrr!*.

Players take turns flipping cards, trying to match animals or backgrounds.
The game supports both Basic and Expert modes, with special card effects
(Octopus, Penguin, Walrus, Crab, Turtle) in Expert Rules Mode.

The game runs for 7 rounds. Each round ends when only one player remains active.
Winners of rounds receive ruby tokens, and the overall winner is the player
with the most rubies at the end.

------------------------------
Files
------------------------------
- Card / CardDeck: card definitions and deck management
- Rubis / RubisDeck: ruby tokens and deck
- Board: 5×5 board management and display
- Player: player info and scoring
- Game: overall game state
- Rules: game logic and validation
- main.cpp: program entry point and game loop

------------------------------
Compilation & Execution
------------------------------
To compile the project, run:

    g++ -std=c++11 -Iinc src/*.cpp main.cpp -o Memoarrr

To run the program:

    ./Memoarrr