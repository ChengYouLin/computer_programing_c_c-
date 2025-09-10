#include <stdio.h>
#include <string.h>
#include <math.h>

// Define constants
#define MAX_PEKOMON 10
#define MAX_NAME_LEN 20

// Pekomon structure
typedef struct {
    char name[MAX_NAME_LEN + 1];
    int atk;
    int hp;
    int spk;
    int duration;
} Pekomon;

// Function to apply status effects
void applyStatusEffect(Pekomon *pekomon) {
    if (pekomon->duration > 0) {
        switch (pekomon->spk) {
            case 1: // Poisonous
                pekomon->hp = (int)ceil(pekomon->hp / 2.0);
                break;
            case 3: // Exhausted
                pekomon->atk = (int)ceil(pekomon->atk / 2.0);
                break;
            case 4: // Paralysis
                pekomon->hp = (int)ceil(pekomon->hp / 2.0);
                break;
            case 5: // Dead
                pekomon->hp = 0;
                break;
        }
        pekomon->duration--;
    }
}

// Function to check if a Pekomon is alive
int isAlive(Pekomon *pekomon) {
    return pekomon->hp > 0;
}

// Function to perform an attack
void performAttack(Pekomon *attacker, Pekomon *defender, int turn, int k) {
    if (attacker->duration > 0 && attacker->spk == 2) {
        // Sleep status: Skip attack
        return;
    }

    int damage = attacker->atk;
    if (turn % k == 0) { // Special attack
        defender->spk = attacker->spk;
        defender->duration = attacker->duration;
    }

    defender->hp -= damage;
    if (defender->hp < 0) defender->hp = 0;
}

// Function to simulate a turn
void simulateTurn(Pekomon *attacker, Pekomon *defender, int turn, int k) {
    // Apply status effects to both Pekomon
    applyStatusEffect(attacker);
    applyStatusEffect(defender);

    // Check if attacker is alive and can perform an action
    if (isAlive(attacker)) {
        performAttack(attacker, defender, turn, k);
    }
}

// Function to find the next alive Pekomon
int findNextAlive(Pekomon team[], int n, int *currentIndex) {
    for (int i = *currentIndex + 1; i < n; i++) {
        if (isAlive(&team[i])) {
            *currentIndex = i;
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    int n, k;
    scanf("%d %d", &n, &k);

    // Read Alice's Pekomon
    Pekomon alice[MAX_PEKOMON];
    for (int i = 0; i < n; i++) {
        scanf("%s %d %d %d %d", alice[i].name, &alice[i].atk, &alice[i].hp, &alice[i].spk, &alice[i].duration);
    }

    // Read Bob's Pekomon
    Pekomon bob[MAX_PEKOMON];
    for (int i = 0; i < n; i++) {
        scanf("%s %d %d %d %d", bob[i].name, &bob[i].atk, &bob[i].hp, &bob[i].spk, &bob[i].duration);
    }

    // Initialize indices for both teams
    int aliceIndex = 0, bobIndex = 0;
    int turn = 1;

    // Battle simulation
    while (1) {
        if (aliceIndex < n && !isAlive(&alice[aliceIndex])) {
            if (!findNextAlive(alice, n, &aliceIndex)) {
                printf("Bob\n");
                for (int i = 0; i < n; i++) {
                    if (isAlive(&bob[i])) {
                        printf("%s %d %d\n", bob[i].name, bob[i].atk, bob[i].hp);
                    }
                }
                break;
            }
        }
        if (bobIndex < n && !isAlive(&bob[bobIndex])) {
            if (!findNextAlive(bob, n, &bobIndex)) {
                printf("Alice\n");
                for (int i = 0; i < n; i++) {
                    if (isAlive(&alice[i])) {
                        printf("%s %d %d\n", alice[i].name, alice[i].atk, alice[i].hp);
                    }
                }
                break;
            }
        }

        // Alice's turn
        if (turn % 2 == 1) {
            simulateTurn(&alice[aliceIndex], &bob[bobIndex], turn, k);
        }
        // Bob's turn
        else {
            simulateTurn(&bob[bobIndex], &alice[aliceIndex], turn, k);
        }

        // Increment turn counter
        turn++;
    }

    return 0;
}
