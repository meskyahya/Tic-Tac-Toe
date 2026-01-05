#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 10 // Maximum grid size

// Global variables for score tracking
int scoreX = 0;
int scoreO = 0;
int draws = 0;

// Function prototypes
void initializeBoard(char board[MAX_SIZE][MAX_SIZE], int size);
void printBoard(char board[MAX_SIZE][MAX_SIZE], int size);
void playerMove(char board[MAX_SIZE][MAX_SIZE], int size, char player);
void aiMove(char board[MAX_SIZE][MAX_SIZE], int size);
int checkWin(char board[MAX_SIZE][MAX_SIZE], int size);
int checkDraw(char board[MAX_SIZE][MAX_SIZE], int size);
void updateScore(char winner);
void printScore();
int findWin(char board[MAX_SIZE][MAX_SIZE], int size, char player, int *row, int *col);

int main () {
    char board[MAX_SIZE][MAX_SIZE]; 
    int size, gameMode, gameOver = 0; 
    char playAgain, currentPlayer = 'X'; // 'X' starts first

    srand(time(NULL)); // Seed for random number generation for ai
    printf("Lets play Tic Tac Toe!\n"); 
    do{ 
        do{ 
            printf("Enter grid size (3-10): ");
            scanf("%d", &size); 
            if (size < 3 || size > 10) { 
                printf("Invalid size. Please enter a grid size between 3 and 10.\n");
            }
        } while (size < 3 || size > 10); // Input validation for grid size
        
        printf("Select Game Mode:\n1. Player vs Player\n2. Player vs AI\nEnter choice ( 1 or 2): ");
        scanf("%d", &gameMode);

        initializeBoard(board, size); // Initialize the game board
        gameOver = 0; 
        currentPlayer = 'X'; // 'X' starts first

        printf("Starting a new game!\n");
        while (!gameOver) { 
            printBoard(board, size);
            if (gameMode == 1) { // Player vs Player mode
                printf("Player %c's turn.\n", currentPlayer); 
                playerMove(board, size, currentPlayer); 
            } else {
                if (currentPlayer == 'X') { 
                    printf("Player %c's turn.\n", currentPlayer);
                    playerMove(board, size, currentPlayer); 
                } else {
                    printf("AI's turn.\n"); 
                    aiMove(board, size);
                }
            }
            if (checkWin(board, size)) {
                printBoard(board, size);
                printf("Player %c wins!\n", currentPlayer);
                updateScore(currentPlayer);
                gameOver = 1; 
            } else if (checkDraw(board, size)) {
                printBoard(board, size);
                printf("It's a draw!\n");
                updateScore('D');
                gameOver = 1;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }
        printScore();

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        printf("\n");
    } while (playAgain == 'y' || playAgain == 'Y');
    
    printf("Thanks for playing! Hope you had fun!\n");
    printScore();
    return 0;  
}

void initializeBoard(char board[MAX_SIZE][MAX_SIZE], int size) { // Initialize the game board with empty spaces
    for (int i = 0; i < size; i++) { // Rows
        for (int j = 0; j < size; j++) { // Columns
            board[i][j] = ' '; // Empty space
        }
    }
} 

void printBoard(char board[MAX_SIZE][MAX_SIZE], int size) { 
    printf("\n"); // Print column numbers
    printf("  "); // Indentation for row numbers
    for (int i = 0; i < size; i++) { // Column headers
        printf("%d ", i + 1);
    }
    printf("\n"); // Print top border
    printf("  "); // Indentation for top border (FIXED: changed from single space to double)
    for (int i = 0; i < size; i++) { // Top border (FIXED: changed from i=1 to i=0)
        printf("+---"); // Cell separator
    }
    printf("+\n"); // New line after top border
    for (int i = 0; i < size; i++) { 
        printf(" %d", i + 1); // Print row number
        for (int j = 0; j < size; j++) { // Print cell contents
            printf("| %c ", board[i][j]); 
        }
        printf("|\n"); 
        printf("  "); // Indentation for row separator  y
        for (int j = 0; j < size; j++) {
            printf("+---");
        }
        printf("+\n");
    }
    printf("\n");
}

void playerMove(char board[MAX_SIZE][MAX_SIZE], int size, char player) {
    int row, col, validMove = 0;
    while (!validMove) {
        printf("Enter row (1-%d): ", size);
        scanf("%d", &row);
        printf("Enter column (1-%d): ", size);
        scanf("%d", &col);
        if (row < 1 || row > size || col < 1 || col > size) {
            printf("Invalid move. Please try again.\n");
        } else if (board[row - 1][col - 1] != ' ') {
            printf("Cell already occupied. Please try again.\n");
        } else {
            board[row - 1][col - 1] = player;
            validMove = 1;
        }
    }
}

void aiMove(char board[MAX_SIZE][MAX_SIZE], int size) {
    int row, col;
 if(findWin(board, size, 'O', &row, &col)) {
        board[row][col] = 'O';
printf("AI plays at (%d, %d) to win.\n", row + 1, col + 1);
        return;
    }
    if(findWin(board, size, 'X', &row, &col)) {
        board[row][col] = 'O';
printf("AI plays at (%d, %d) to block player.\n", row + 1, col + 1);
        return;
    }
    int moved = 0;
    while (!moved) {
        row = rand() % size;
        col = rand() % size;
        if (board[row][col] == ' ') {
            board[row][col] = 'O';
            printf("AI plays at (%d, %d).\n", row + 1, col + 1);
            moved = 1;
        }
    }
}

int findWin (char board[MAX_SIZE][MAX_SIZE], int size, char player, int *row, int *col) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = player;
                if (checkWin(board, size)) {
                    board[i][j] = ' ';
                    *row = i;
                    *col = j;
                    return 1;
                }
                board[i][j] = ' ';
            }
        }
    }
    return 0;
}

int checkWin(char board[MAX_SIZE][MAX_SIZE], int size) {
    // Check rows
    for (int i = 0; i < size; i++) {
        int win = 1;
        for (int j = 1; j < size; j++) {
            if (board[i][j] != board[i][0] || board[i][j] == ' ') {
                win = 0;
                break;
            }
        }
        if (win && board[i][0] != ' ') return 1;  
    }
    // Check columns
    for (int i = 0; i < size; i++) {
        int win = 1;
        for (int j = 1; j < size; j++) {
            if (board[j][i] != board[0][i] || board[j][i] == ' ') {
                win = 0;
                break;
            }
        }
        if (win && board[0][i] != ' ') return 1;
    }
    // Check main diagonal
    int win = 1;
    for (int i = 1; i < size; i++) {
        if (board[i][i] != board[0][0] || board[i][i] == ' ') {
            win = 0;
            break;
        }
    }
    if (win && board[0][0] != ' ') return 1;
    // Check anti-diagonal
    win = 1;
    for (int i = 1; i < size; i++) {
        if (board[i][size - i - 1] != board[0][size - 1] || board[i][size - i - 1] == ' ') {
            win = 0;
            break;
        }
    }
    if (win && board[0][size - 1] != ' ') return 1;
    return 0;
}

int checkDraw(char board[MAX_SIZE][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

void updateScore(char winner) {
    if (winner == 'X') {
        scoreX++;
    } else if (winner == 'O') {
        scoreO++;
    } else if (winner == 'D') {
        draws++;
    }
}

void printScore() {
    printf("Score:\nPlayer X: %d\nPlayer O: %d\nDraws: %d\n", scoreX, scoreO, draws);
}
