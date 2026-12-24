#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char board[9] = {'1','2','3','4','5','6','7','8','9'};

void drawBoard(){
    printf("    |    |    \n");
    printf(" %c  | %c  | %c \n", board[0], board[1], board[2]);
    printf("____|____|____\n");
    printf("    |    |    \n");
    printf(" %c  | %c  | %c \n", board[3], board[4], board[5]);
    printf("____|____|____\n");
    printf("    |    |    \n");
    printf(" %c  | %c  | %c \n", board[6], board[7], board[8]);
    printf("    |    |    \n");
}    

int checkWin(){
        int wins[8][3] = {
            {0,1,2}, {3,4,5}, {6,7,8},     // rows
            {0,3,6}, {1,4,7}, {2,5,8},     // colimns
            {0,4,8}, {2,4,6}               // diagonals
        };
        for(int i = 0; i< 8; i++){
            if(board[wins[i][0]] == board[wins[i][1]] &&
                board[wins[i][1]] == board[wins[i][2]])
                return 1;
            }
        return 0;
}

// 1 if the box is still empty, otherwise 0
int isFree(int i) {
    if (board[i] != 'X' && board[i] != 'O')
        return 1;
    else
        return 0;
}

// Finds a box where 'symbol' can complete a line. Returns index 0-8, or -1.
int findWinningMove(char symbol)
{
    int wins[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (int i = 0; i < 8; i++)
    {
        int a = wins[i][0], b = wins[i][1], c = wins[i][2];
        if (board[a] == symbol && board[b] == symbol && isFree(c))
            return c;
        if (board[a] == symbol && board[c] == symbol && isFree(b))
            return b;
        if (board[b] == symbol && board[c] == symbol && isFree(a))
            return a;
    }
    return -1;
}

// The computer's brain: returns an index 0-8
int computerMove()
{
    int pos;
    pos = findWinningMove('O'); // 1. win if possible
    if (pos != -1)
        return pos;
    pos = findWinningMove('X'); // 2. block the player
    if (pos != -1)
        return pos;
    if (isFree(4))
        return 4; // 3. take the center
    do
    { 
        pos = rand() % 9;
    } while (!isFree(pos));  // 4. otherwise pick a random empty box
    return pos;
}

int playPVP(){

    int move, moves = 0;      // moves----> Counts how many valid moves have been played
    char player = 'X';
    char name1[50], name2[50];

    printf("Enter The Name Of Player 1 (X) ");
    scanf("%49s", name1);
    printf("Enter The Name Of Player 2 (O) ");
    scanf("%49s", name2);

    while(1){
        drawBoard();
        char *currentName = (player == 'X')? name1 : name2;
        printf("%s (%c) , enter position (1 to 9): ", currentName, player);

        if(scanf("%d", &move) != 1){
            while(getchar() != '\n');     // clear bad input
            printf("Invalid input. Enter a number.\n");
            continue;
        }

        if(move < 1 || move > 9 || board[move-1] == 'X' || board[move-1] == 'O'){
            printf("Invalid move. Try again.\n");
            continue;
        }

        board[move-1] = player;
        moves++;

        if(checkWin()){
            drawBoard();
            printf("Player %s wins \n", currentName);
            break;
        }

        if(moves == 9){
            drawBoard();
            printf("It's a draw\n");
            break;
        }

        if(player == 'X'){
            player = 'O';
        }else{
            player = 'X';
        }

    }
    return 0;
}

int playVScomputer(){
    int move, moves = 0;
    char player = 'X';
    char name1[50], name2[50] = "Computer";

    srand(time(NULL)); // makes the random choice different each game

    printf("=== TIC TAC TOE: You (X) vs Computer (O) ===\n\n");

    // Ask for the player's name
    printf("Enter your name (X): ");
    scanf("%49s", name1);

    while (1)
    {
        drawBoard();

        char *currentName = (player == 'X') ? name1 : name2;

        if (player == 'O')
        {
            // Computer's turn: no typing, no validation needed
            move = computerMove() + 1;         
            printf("%s (%c) chooses position %d\n", currentName, player, move);
        }
        else
        {
            // Human's turn
            printf("%s (%c), enter position (1 to 9): ", currentName, player);
            if (scanf("%d", &move) != 1)        //is it a number or not
            {
                while (getchar() != '\n');
                printf("Invalid input. Enter a number.\n");
                continue;
            }
            if (move < 1 || move > 9 ||
                board[move - 1] == 'X' || board[move - 1] == 'O')
            {
                printf("Invalid move. Try again.\n");
                continue;
            }
        }

        board[move - 1] = player;
        moves++;

        if (checkWin())
        {
            drawBoard();
            printf("%s wins!\n", currentName);
            break;
        }
        if (moves == 9)
        {
            drawBoard();
            printf("It's a draw!\n");
            break;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
    return 0;
}

int main(){
    int x = 0;
    int c;

    printf("-----LET'S PLAY-----\n=====TIC TAC TOE=====\n\n");
    printf("1. Player vs Player\n");
    printf("2. Player vs Computer\n");

    while(x != 1 && x != 2){
        printf("Enter your choice (1 or 2): ");

        if(scanf("%d", &x) != 1){
            x = 0;                      // a letter was typed
        }

        // throw away the rest of the line
        while((c = getchar()) != '\n' && c != EOF);

        if(c == EOF){
            return 0;                   // no more input
        }
    }

    if(x == 1){
        playPVP();
    }else{
        playVScomputer();
    }

    return 0;
}