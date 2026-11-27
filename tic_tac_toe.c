#include <ctype.h>
#include <stdio.h>

#define SIZE 3

static void initBoard(char board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = (char)('1' + (r * SIZE + c));
        }
    }
}

static void printBoard(const char board[SIZE][SIZE]) {
    printf("\n");
    for (int r = 0; r < SIZE; r++) {
        printf(" %c | %c | %c \n", board[r][0], board[r][1], board[r][2]);
        if (r < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard leftover characters until newline or EOF */
    }
}

static int isCellAvailable(const char board[SIZE][SIZE], int choice) {
    if (choice < 1 || choice > 9) {
        return 0;
    }
    int idx = choice - 1;
    int r = idx / SIZE;
    int c = idx % SIZE;
    return (board[r][c] != 'X' && board[r][c] != 'O');
}

static void makeMove(char board[SIZE][SIZE], int choice, char player) {
    int idx = choice - 1;
    int r = idx / SIZE;
    int c = idx % SIZE;
    board[r][c] = player;
}

static char checkWinner(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }
    return ' ';
}

static int isBoardFull(const char board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                return 0;
            }
        }
    }
    return 1;
}

static void printRules(void) {
    printf("\n=== HOW TO PLAY ===\n");
    printf("- Two players take turns placing 'X' and 'O' on a 3x3 board.\n");
    printf("- Enter a cell number from 1 to 9 to place your mark.\n");
    printf("- First player to align 3 marks horizontally, vertically, or diagonally wins.\n");
    printf("- If all 9 cells fill with no winner, the round ends in a draw.\n");
}

static int askPlayAgain(void) {
    char answer = '\0';
    while (1) {
        printf("Play another round? (Y/N): ");
        if (scanf(" %c", &answer) != 1) {
            printf("Invalid input. Please enter Y or N.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        char lower = (char)tolower((unsigned char)answer);
        if (lower == 'y') {
            return 1;
        }
        if (lower == 'n') {
            return 0;
        }
        printf("Please enter Y for yes or N for no.\n");
    }
}

static void playMatch(int *xWins, int *oWins, int *draws) {
    do {
        char board[SIZE][SIZE];
        char currentPlayer = 'X';
        initBoard(board);

        while (1) {
            printBoard(board);
            int choice = 0;
            printf("Player %c, enter cell (1-9): ", currentPlayer);

            if (scanf("%d", &choice) != 1) {
                printf("Invalid input! Please enter a number from 1 to 9.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();

            if (!isCellAvailable(board, choice)) {
                printf("Cell unavailable or out of range! Try again.\n");
                continue;
            }

            makeMove(board, choice, currentPlayer);

            char winner = checkWinner(board);
            if (winner == 'X' || winner == 'O') {
                printBoard(board);
                printf("Player %c wins the round!\n", winner);
                if (winner == 'X') {
                    (*xWins)++;
                } else {
                    (*oWins)++;
                }
                break;
            }

            if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                (*draws)++;
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    } while (askPlayAgain());
}

int main(void) {
    int xWins = 0, oWins = 0, draws = 0;
    char choice = '\0';

    while (1) {
        printf("\n=== TIC-TAC-TOE ===\n");
        printf("[P] Play Two-Player Match\n");
        printf("[S] View Scoreboard\n");
        printf("[R] Rules\n");
        printf("[E] Exit\n");
        printf("Choose an option (P/S/R/E): ");

        if (scanf(" %c", &choice) != 1) {
            printf("Invalid input. Please enter P, S, R, or E.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch ((char)tolower((unsigned char)choice)) {
            case 'p':
                playMatch(&xWins, &oWins, &draws);
                break;
            case 's':
                printf("\nScoreboard -> Player X: %d | Player O: %d | Draws: %d\n",
                       xWins, oWins, draws);
                break;
            case 'r':
                printRules();
                break;
            case 'e':
                printf("Exiting game. Goodbye!\n");
                return 0;
            default:
                printf("Unknown option '%c'. Please choose P, S, R, or E.\n", choice);
                break;
        }
    }
}