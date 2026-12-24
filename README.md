# Tic-Tac-Toe in C

A Tic-Tac-Toe game that runs in the terminal, made as a college project.

## Game modes
1. **Player vs Player**
2. **Player vs Computer** (you are X, the computer is O)

## How to play
1. Choose a mode by typing 1 or 2.
2. Enter your name as one word, without spaces.
3. Type a number from 1 to 9 to place your mark.
4. Get three in a row (across, down or diagonal) to win. A full board with no winner is a draw.

## How the computer plays
1. Takes a winning move if it has one
2. Otherwise blocks your winning move
3. Otherwise takes the centre
4. Otherwise picks a random empty box

## How to run
```
gcc Tic-Tac-Toe.c -o tictactoe
.\tictactoe
```
On Linux or macOS, use `./tictactoe` to run it.

## Author
Bilash Sarkar
