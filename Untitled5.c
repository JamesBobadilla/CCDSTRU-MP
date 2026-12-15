#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int R_set[3][3]; // Player R's pieces
    int B_set[3][3]; // Player B's pieces
    int S_set[3][3]; // Selected pieces
    int T_set[3][3]; // Targeted pieces

    int good_move; 
    int go;        // 1 = Player R's turn, 0 = Player B's turn
    int start;     // Setup phase flag
    int over;      // Game over flag
    int found;     // Internal flag for Replace logic
    int val;       // Turn counter
} GameState;

// Forward declaration
int in_M(int r, int c);
void Expand(GameState *state, int r, int c); 
void CheckOverCondition(GameState *state);
void PrintBoard(GameState *state);
void Remove(GameState *state, int r, int c);
void Replace(GameState *state, int r, int c);
void Expand(GameState *state, int r, int c);
void Update(GameState *state, int r, int c);
void NextPlayerMove(GameState *state, int r, int c);
void GameOver(GameState *state);
void PlayGame();

// Checks if a coordinate is strictly within our 3x3 board.
int in_M(int r, int c) {
    return (r >= 0 && r < 3 && c >= 0 && c < 3);
}

void CheckOverCondition(GameState *state) {
    int count_R = 0, count_B = 0, count_F = 0;
    int i, j;
    
    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            if (state->R_set[i][j]) count_R++;
            else if (state->B_set[i][j]) count_B++;
            else count_F++;
        }
    }

    int wipeout = (!state->start && ((count_R > 0 && count_B == 0) || (count_R == 0 && count_B > 0)));

    if (count_F == 3 || state->val >= 20 || wipeout) {
        state->over = 1;
    } else {
        state->over = 0;
    }
}

void PrintBoard(GameState *state) {
    printf("  Current Board (Turn %d):\n\n", state->val);
    printf("    0   1   2\n");

    int i, j;
    for (i = 0; i < 3; i++) {
        printf(" %d ", i);

        for (j = 0; j < 3; j++) {

            if (state->R_set[i][j]) {
                if (state->S_set[i][j]) printf("[\x1b[31mR\x1b[0m]");
                else printf(" \x1b[31mR\x1b[0m ");
            } else if (state->B_set[i][j]) {
                if (state->S_set[i][j]) printf("[\x1b[34mB\x1b[0m]");
                else printf(" \x1b[34mB\x1b[0m ");
            } else {
                printf(" . ");
            }

            if (j < 2) {
                printf("|");
            }
        }
        
        printf("\n"); 

        if (i < 2) {
            printf("   ---+---+---\n"); 
        }
    }
    printf("\n");
}

void Remove(GameState *state, int r, int c) {
    if (in_M(r, c)) {
        if (state->go == 1) {
            state->R_set[r][c] = 0;
        } else {
            state->B_set[r][c] = 0;
        }
        
        state->S_set[r][c] = 0;
        state->T_set[r][c] = 0;
    }
}

void Replace(GameState *state, int r, int c) {
    if (in_M(r, c)) {
        state->found = 0;

        if (state->go == 1) {
            if (state->B_set[r][c]) { state->B_set[r][c] = 0; state->found = 1; }
            if (state->R_set[r][c]) { state->found = 1; }
            if (!state->R_set[r][c]) { state->R_set[r][c] = 1; } // Claims the spot
        } else {
            if (state->R_set[r][c]) { state->R_set[r][c] = 0; state->found = 1; }
            if (state->B_set[r][c]) { state->found = 1; }
            if (!state->B_set[r][c]) { state->B_set[r][c] = 1; } // Claims the spot
        }

        // Chain reaction logic
        if (state->found == 1 && !state->S_set[r][c]) {
            state->S_set[r][c] = 1;
            state->found = 0;
        } else if (state->found == 1 && state->S_set[r][c] && !state->T_set[r][c]) {
            state->T_set[r][c] = 1;
            Expand(state, r, c);
        }
    }
}

void Expand(GameState *state, int r, int c) {
    if (in_M(r, c)) {
        int u_r = r - 1, u_c = c; // Up
        int d_r = r + 1, d_c = c; // Down
        int k_r = r, k_c = c - 1; // Left
        int right_r = r, right_c = c + 1; // Right

        Remove(state, r, c);

        if (state->go == 1) {
            if (in_M(u_r, u_c)) Replace(state, u_r, u_c);
        } else {
            if (in_M(d_r, d_c)) Replace(state, d_r, d_c);
        }

        if (in_M(k_r, k_c)) Replace(state, k_r, k_c);
        if (in_M(right_r, right_c)) Replace(state, right_r, right_c);
    }
}

void Update(GameState *state, int r, int c) {
    if (in_M(r, c)) {
        state->good_move = 0;

        if (!state->S_set[r][c]) {
            state->S_set[r][c] = 1;
            state->good_move = 1; 
        } else if (state->good_move == 0 && state->S_set[r][c] && !state->T_set[r][c]) {
            state->T_set[r][c] = 1;
            Expand(state, r, c);
        }
    }
}

void NextPlayerMove(GameState *state, int r, int c) {
    if (in_M(r, c)) {
        CheckOverCondition(state);

        if (state->over == 0 && state->start == 1 && state->go == 1) {
            state->R_set[r][c] = 1;
            state->S_set[r][c] = 1;
            state->good_move = 1;
        } 
        else if (state->over == 0 && state->start == 1 && state->go == 0) {
            state->B_set[r][c] = 1;
            state->S_set[r][c] = 1;
            state->good_move = 1;
        }
        else if (state->over == 0 && state->start == 0 && ((state->go == 1 && state->R_set[r][c]) || (state->go == 0 && state->B_set[r][c]))) {
            Update(state, r, c);
            state->good_move = 1;
        }

        int count_R = 0, count_B = 0;
        int i, j;

        for(i = 0; i < 3; i++) {
            for(j = 0; j < 3; j++) {
                if (state->R_set[i][j]) count_R++;
                if (state->B_set[i][j]) count_B++;
            }
        }
        if (state->start == 1 && count_R == 1 && count_B == 1) {
            state->start = 0;
        }

        if (state->over == 0 && state->good_move == 1) {
            state->good_move = 0;
            state->go = !state->go;
            state->val = state->val + 1;
        }

        CheckOverCondition(state);
    }
}

void GameOver(GameState *state) {
    if (state->over != 0) {
        int count_R = 0, count_B = 0;
        int i, j;

        for(i = 0; i < 3; i++) {
            for(j = 0; j < 3; j++) {
                if (state->R_set[i][j]) count_R++;
                if (state->B_set[i][j]) count_B++;
            }
        }

        if (count_R > count_B) {
            printf("Result: \x1b[31mR\x1b[0m wins!\n");
        } else if (count_R < count_B) {
            printf("Result: \x1b[34mB\x1b[0m wins!\n");
        } else {
            printf("Result: Draw!\n");
        }
    }
}

void PlayGame() {
    GameState state = {0}; 
    
    state.go = 1;
    state.start = 1;

    int r, c;
    int invalid_move = 0;

    printf("--- Game Started ---\n\n");

    while (!state.over) {
        system("cls");
        
        if (invalid_move) {
            printf(">>> INVALID MOVE! Try again. <<<\n\n");
            invalid_move = 0;
        }

        if (state.start) {
            printf("Setup Phase: Each player places one piece on an empty spot.\n\n");
        } else {
            printf("Normal Phase: Select your piece and select it again to expand.\n\n");
        }
        
        PrintBoard(&state);
        
        printf("TURN %d: ", state.val + 1);

        if (state.go == 1) {
            printf("Player \x1b[31mR\x1b[0m's turn. ");
        } else {
            printf("Player \x1b[34mB\x1b[0m's turn. ");
        }
        
        printf("Enter row and column (e.g. '1 1'): ");
        
        if (scanf("%d %d", &r, &c) != 2) {
            while (getchar() != '\n');
            
            invalid_move = 1; 
        } 
        else {
            int previous_turn = state.val;
            
            NextPlayerMove(&state, r, c);

            if (state.val == previous_turn && !state.over) {
                invalid_move = 1;
            }
        }
    }

    if (state.over) {
        system("cls");
        PrintBoard(&state);
        printf("Game Over!\n");
        GameOver(&state);
        
        printf("\nPress Enter to return to the Main Menu...");
        while (getchar() != '\n');
        getchar();
    }
}

int main() {
    int choice = 0;

    while (choice != 3) {
        system("cls");

        printf("============================\n");
        printf("          MAIN MENU          \n");
        printf("============================\n");
        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Quit\n");
        printf("============================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); 
        } 
        else {
            if (choice == 1) {
                PlayGame();
            } 
            else if (choice == 2) {
                system("cls");

                printf("Goal of the Game\n\n");
                printf("The game is played on a 3x3 grid. The objective is to have the most pieces on the board when the game ends.\n\n");
        
                printf("Starting the Game (Setup Phase)\n\n");
                printf("Player 1 (\x1b[31mRed\x1b[0m) goes first and places a single piece anywhere on the empty board. This starting piece is automatically \"charged\" (Level 2).\n");
                printf("Player 2 (\x1b[34mBlue\x1b[0m) then places their single piece anywhere else. This piece is also automatically \"charged\".\n\n");
        
                printf("Taking Your Turn\n\n");
                printf("On your turn, you must click on a piece you already own.\n");
                printf("Upgrading: If you click a normal piece (Level 1), it becomes \"charged\" (Level 2).\n");
                printf("Exploding: If you click a charged piece, it explodes!\n\n");
        
                printf("How Explosions Work\n\n");
                printf("When a piece explodes, it vanishes from its current spot and shoots pieces into neighboring squares.\n");
                printf("Direction Matters: \x1b[31mRed\x1b[0m shoots pieces Up, Left, and Right. \x1b[34mBlue\x1b[0m shoots pieces Down, Left, and Right.\n");
                printf("Hitting Empty Squares: You gain a new, normal piece on that square.\n");
                printf("Hitting Your Own Normal Pieces: They immediately become charged.\n");
                printf("Capturing Enemies: If your explosion hits an opponent's normal piece, you steal it! It changes to your color and becomes charged.\n");
                printf("Chain Reactions: If your explosion hits any piece (yours or your opponent's) that is already charged, that piece will instantly explode too, causing a chain reaction!\n\n");
        
                printf("Winning the Game\n\n");
                printf("The game ends instantly if any of these three things happen:\n");
                printf("1. A player loses all of their pieces.\n");
                printf("2. The board gets 3 spaces left.\n");
                printf("3. The game reaches Turn 20.\n\n");
                printf("Once the game ends, count the pieces. The player with the most pieces on the board wins (or it's a draw if there is a tie)!\n");
                
                printf("\nPress Enter to return to the Main Menu...");
                while (getchar() != '\n');
                getchar();
            }
            else if (choice == 3) {
                system("cls");
                printf("Exiting the game. Goodbye!\n");
            } 
        }
    }

    return 0; 
}
