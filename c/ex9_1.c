#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MONSTERS 6
#define MAX_NAME_LEN 100
#define BOARD_ROWS 5
#define BOARD_COLS 6
#define MAX_INPUT_ROWS 10000
#define MAX_TYPE 6

typedef struct {
    char name[MAX_NAME_LEN];
    char type[10];
    int attack;
    int recovery;
    double finalDamage;
    double finalRecovery;
} Monster;

typedef struct {
    char grid[BOARD_ROWS][BOARD_COLS];
    int normalCount[MAX_TYPE];
    int reinforcedCount[MAX_TYPE];
    int comboCount[MAX_TYPE];
} Board;

// Monster list and other global variables
Monster monsters[MAX_MONSTERS];
int monsterCount = 0;
char inputRunestones[MAX_INPUT_ROWS][BOARD_COLS + 1];
int inputRows = 0;

// Type mapping
int getTypeIndex(char c) {
    switch (c) {
        case 'W': case 'w': return 0; // Water
        case 'F': case 'f': return 1; // Fire
        case 'E': case 'e': return 2; // Earth
        case 'L': case 'l': return 3; // Light
        case 'D': case 'd': return 4; // Dark
        case 'H': case 'h': return 5; // Health
        default: return -1;
    }
}

// Parse monster information
void parseMonster(char *line) {
    static Monster *currentMonster = NULL;

    if (strstr(line, "----")) {
        if (monsterCount < MAX_MONSTERS) {
            currentMonster = &monsters[monsterCount++];
        }
        return;
    }

    if (currentMonster) {
        if (strstr(line, "NAME")) {
            sscanf(line, "NAME : %[^\n]", currentMonster->name);
        } else if (strstr(line, "TYPE")) {
            sscanf(line, "TYPE : %[^\n]", currentMonster->type);
        } else if (strstr(line, "ATTACK")) {
            sscanf(line, "ATTACK : %d", &currentMonster->attack);
        } else if (strstr(line, "RECOVERY")) {
            sscanf(line, "RECOVERY : %d", &currentMonster->recovery);
        }
    }
}

// Clear matched runestones recursively
void clearMatches(Board *board, int row, int col, char type, int *count) {
    if (row < 0 || row >= BOARD_ROWS || col < 0 || col >= BOARD_COLS || board->grid[row][col] != type) {
        return;
    }

    board->grid[row][col] = '-';
    (*count)++;

    // Recursively clear adjacent runestones
    clearMatches(board, row + 1, col, type, count);
    clearMatches(board, row - 1, col, type, count);
    clearMatches(board, row, col + 1, type, count);
    clearMatches(board, row, col - 1, type, count);
}

// Dissolve runestones on the board
void dissolveRunestones(Board *board) {
    int matched = 1;

    while (matched) {
        matched = 0;

        // Check rows for matches
        for (int i = 0; i < BOARD_ROWS; i++) {
            for (int j = 0; j < BOARD_COLS - 2; j++) {
                if (board->grid[i][j] != '-' &&
                    board->grid[i][j] == board->grid[i][j + 1] &&
                    board->grid[i][j] == board->grid[i][j + 2]) {
                    char type = board->grid[i][j];
                    int count = 0;
                    clearMatches(board, i, j, type, &count);

                    int typeIndex = getTypeIndex(type);
                    if (typeIndex != -1) {
                        if (type >= 'A' && type <= 'Z') {
                            board->reinforcedCount[typeIndex] += count;
                        } else {
                            board->normalCount[typeIndex] += count;
                        }
                        board->comboCount[typeIndex]++;
                    }
                    matched = 1;
                }
            }
        }

        // Check columns for matches
        for (int j = 0; j < BOARD_COLS; j++) {
            for (int i = 0; i < BOARD_ROWS - 2; i++) {
                if (board->grid[i][j] != '-' &&
                    board->grid[i][j] == board->grid[i + 1][j] &&
                    board->grid[i][j] == board->grid[i + 2][j]) {
                    char type = board->grid[i][j];
                    int count = 0;
                    clearMatches(board, i, j, type, &count);

                    int typeIndex = getTypeIndex(type);
                    if (typeIndex != -1) {
                        if (type >= 'A' && type <= 'Z') {
                            board->reinforcedCount[typeIndex] += count;
                        } else {
                            board->normalCount[typeIndex] += count;
                        }
                        board->comboCount[typeIndex]++;
                    }
                    matched = 1;
                }
            }
        }
    }
}

// Calculate final damage and recovery for each monster
void calculateFinalValues(Board *board) {
    for (int i = 0; i < monsterCount; i++) {
        Monster *monster = &monsters[i];
        int typeIndex = getTypeIndex(monster->type[0]);

        if (typeIndex != -1) {
            double runestonesBase = board->normalCount[typeIndex] * 0.25 +
                                    board->reinforcedCount[typeIndex] * 0.4 +
                                    (board->comboCount[typeIndex] > 0 ? 0.25 : 0.0);

            monster->finalDamage = monster->attack * runestonesBase;
            monster->finalRecovery = monster->recovery * (board->normalCount[5] * 0.25 +
                                                           board->reinforcedCount[5] * 0.4 +
                                                           (board->comboCount[5] > 0 ? 0.25 : 0.0));
        } else {
            monster->finalDamage = 0;
            monster->finalRecovery = 0;
        }
    }
}

// Compare function for sorting monsters by damage (descending)
int compareMonsters(const void *a, const void *b) {
    const Monster *m1 = (const Monster *)a;
    const Monster *m2 = (const Monster *)b;

    if (m1->finalDamage != m2->finalDamage) {
        return (m2->finalDamage > m1->finalDamage) ? 1 : -1;
    }
    return 0;
}

// Print the results
void printOutput() {
    qsort(monsters, monsterCount, sizeof(Monster), compareMonsters);

    for (int i = 0; i < monsterCount; i++) {
        printf("-------------------------------------------\n");
        printf("| %-41s |\n", monsters[i].name);
        printf("| Damage : %-10.0f | Recovery : %-10.0f |\n", monsters[i].finalDamage, monsters[i].finalRecovery);
        printf("-------------------------------------------\n");
    }
}

int main() {
    char line[200];
    Board board = {0};

    // Read monster data
    while (fgets(line, sizeof(line), stdin)) {
        if (strstr(line, "--------------------")) {
            break;
        }
        parseMonster(line);
    }

    // Read runestones data
    while (fgets(line, sizeof(line), stdin)) {
        if (strstr(line, "------")) {
            break;
        }
        strcpy(inputRunestones[inputRows++], line);
    }

    // Load the last 5 rows into the board
    for (int i = 0; i < BOARD_ROWS; i++) {
        strcpy(board.grid[i], inputRunestones[inputRows - BOARD_ROWS + i]);
    }

    // Simulate dissolving runestones
    dissolveRunestones(&board);

    // Calculate final values
    calculateFinalValues(&board);

    // Print results
    printOutput();

    return 0;
}