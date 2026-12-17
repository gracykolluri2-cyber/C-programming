#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char board[3][3];

void initBoard();
void printBoard();
int isMovesLeft();
char checkWinner();
void playerMove(char symbol);
void computerMove(char compSym, char playerSym);

int main() {
    int mode, playAgain = 1;
    srand((unsigned int)time(NULL));

    while (playAgain) {
        initBoard();
        char winner = ' ';
        int turn = 0; // 0 = Player 1 (X), 1 = Player 2 / Computer (O)

        printf("\n=== TIC-TAC-TOE IN C ===\n");
        printf("1. Single Player (vs Computer)\n");
        printf("2. Two Players (Local)\n");
        printf("Choose game mode (1 or 2): ");
        if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
            printf("Invalid choice! Defaulting to Single Player.\n");
            mode = 1;
            while (getchar() != '\n');
        }

        while (winner == ' ' && isMovesLeft()) {
            printBoard();
            if (turn == 0) {
                printf("Player 1 (X)'s turn:\n");
                playerMove('X');
                turn = 1;
            } else {
                if (mode == 1) {
                    printf("Computer (O) is making a move...\n");
                    computerMove('O', 'X');
                } else {
                    printf("Player 2 (O)'s turn:\n");
                    playerMove('O');
                }
                turn = 0;
            }
            winner = checkWinner();
        }

        printBoard();
        if (winner == 'X') {
            printf("Result: Player 1 (X) wins!\n");
        } else if (winner == 'O') {
            if (mode == 1)
                printf("Result: Computer (O) wins!\n");
            else
                printf("Result: Player 2 (O) wins!\n");
        } else {
            printf("Result: It's a draw!\n");
        }

        printf("\nPlay again? (1 = Yes, 0 = No): ");
        if (scanf("%d", &playAgain) != 1) {
            playAgain = 0;
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}

void initBoard() {
    char num = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = num++;
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf("  %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) {
            printf(" ---+---+---\n");
        }
    }
    printf("\n");
}

int isMovesLeft() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return 1;
            }
        }
    }
    return 0;
}

char checkWinner() {
    // Check rows & columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return ' ';
}

void playerMove(char symbol) {
    int cell;
    while (1) {
        printf("Enter cell number (1-9): ");
        if (scanf("%d", &cell) != 1) {
            printf("Invalid input! Enter a number from 1 to 9.\n");
            while (getchar() != '\n');
            continue;
        }

        if (cell < 1 || cell > 9) {
            printf("Out of range! Choose between 1 and 9.\n");
            continue;
        }

        int row = (cell - 1) / 3;
        int col = (cell - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            printf("Cell %d is already taken! Pick another.\n", cell);
        } else {
            board[row][col] = symbol;
            break;
        }
    }
}

void computerMove(char compSym, char playerSym) {
    char symbols[2] = {compSym, playerSym};

    // 1. Try to win, or 2. Block player's winning move
    for (int s = 0; s < 2; s++) {
        char target = symbols[s];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    char backup = board[i][j];
                    board[i][j] = target;
                    if (checkWinner() == target) {
                        board[i][j] = compSym;
                        return;
                    }
                    board[i][j] = backup;
                }
            }
        }
    }

    // 3. Take center if free
    if (board[1][1] != 'X' && board[1][1] != 'O') {
        board[1][1] = compSym;
        return;
    }

    // 4. Otherwise pick a random available cell
    int emptyCells[9][2], count = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                emptyCells[count][0] = i;
                emptyCells[count][1] = j;
                count++;
            }
        }
    }

    if (count > 0) {
        int pick = rand() % count;
        board[emptyCells[pick][0]][emptyCells[pick][1]] = compSym;
    }
}
