#include <stdio.h>
#include <stdlib.h>

#define SIZE 4   // corresponds to C: x < 4

char board[SIZE][SIZE];

void initializeBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void displayBoard() {
    int i, j;
    printf("\n   ");
    for(i = 0; i < SIZE; i++) printf("%d ", i);
    printf("\n");

    for(i = 0; i < SIZE; i++) {
        printf("%d  ", i);
        for(j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

void expand(int x, int y, char player) {
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    int i;
    for(i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if(isValid(nx, ny)) {
            // Replace or occupy
            board[nx][ny] = player;
        }
    }
}

void makeMove(int x, int y, char player) {
    if(!isValid(x,y)) return;

    // Place
    board[x][y] = player;

    // Expand (based on your Expand(pos))
    expand(x, y, player);
}

int countTiles(char player) {
    int i, j, count = 0;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == player)
                count++;
        }
    }
    return count;
}

int countEmptySpaces() {
    int i, j, count = 0;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == '.')
                count++;
        }
    }
    return count;
}

int isBoardFull() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == '.')
                return 0;
        }
    }
    return 1;
}

int main() {
    int x, y;
    char current = 'R';

    initializeBoard();

    while(!isBoardFull()) {
        displayBoard();

        printf("\nPlayer %c turn\n", current);
        printf("Enter position (row col): ");
        scanf("%d %d", &x, &y);

        if(!isValid(x,y)) {
            printf("Invalid move!\n");
            continue;
        }

        makeMove(x, y, current);

        // Switch player
        current = (current == 'R') ? 'B' : 'R';
    }

    displayBoard();

    int rScore = countTiles('R');
    int bScore = countTiles('B');

    printf("\nFinal Score:\n");
    printf("R: %d\n", rScore);
    printf("B: %d\n", bScore);

    if(rScore > bScore)
        printf("R wins!\n");
    else if(bScore > rScore)
        printf("B wins!\n");
    else
        printf("Draw!\n");

    return 0;
}
