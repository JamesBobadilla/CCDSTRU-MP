#include <stdio.h>
#include <stdlib.h>

#define SIZE 4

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
            board[nx][ny] = player;
        }
    }
}

void makeMove(int x, int y, char player) {
    if(!isValid(x,y)) return;

    if (board[x][y] == player) {
        board[x][y] = '.';
        expand(x, y, player);
    }

    else {
        board[x][y] = player;
    }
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

int main() {
    int x, y;
    char current = 'r'; 

    initializeBoard();

    while(countEmptySpaces() != 3 && countEmptySpaces() != 0) {
        displayBoard();

        printf("\nPlayer %c turn\n", current);
        printf("Enter position (row col): ");
        scanf("%d %d", &x, &y);

        if(!isValid(x,y)) {
            printf("Invalid move! Out of bounds.\n");
            continue;
        }

        makeMove(x, y, current);

        current = (current == 'r') ? 'b' : 'r';
    }

    displayBoard();

    int rScore = countTiles('r');
    int bScore = countTiles('b');

    printf("\nGame Over! Exactly 3 free spaces remaining, or all cells taken.\n");
    printf("\nFinal Score:\n");
    printf("r: %d\n", rScore);
    printf("b: %d\n", bScore);

    if(rScore > bScore)
        printf("r wins!\n");
    else if(bScore > rScore)
        printf("b wins!\n");
    else
        printf("Draw!\n");

    return 0;
}
