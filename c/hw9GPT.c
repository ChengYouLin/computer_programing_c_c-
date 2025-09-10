#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX 50000

typedef struct {
    char name[21];
    int atk;
    int hp;
    int spk;
    int a;
} Pokemon;

void normalAttack(Pokemon *attacker, Pokemon *opponent) {
    if (opponent->hp > 0) {
        opponent->hp -= attacker->atk;
    }
}

void specialAttack(Pokemon *attacker, Pokemon *opponent, int *spkDuration) {
    if (*spkDuration > 0) {
        switch (attacker->spk) {
            case 1: // Poisonous
                opponent->hp = (int)ceil(opponent->hp / 2.0);
                break;
            case 2: // Sleep
                // Skip opponent's turn
                break;
            case 3: // Exhausted
                opponent->atk = (int)ceil(opponent->atk / 2.0);
                break;
            case 4: // Paralysis
                opponent->hp = (int)ceil(opponent->hp / 2.0);
                break;
            case 5: // Deadly
                opponent->hp = 0;
                break;
        }
        (*spkDuration)--;
    }
}

void updateField(Pokemon team[], int *currentIndex, int teamSize) {
    while (*currentIndex != -1 && team[*currentIndex].hp <= 0) {
        (*currentIndex)++;
        if (*currentIndex >= teamSize) {
            *currentIndex = -1; // Team is defeated
        }
    }
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);

    Pokemon alice[MAX], bob[MAX];
    for (int i = 0; i < n; i++) {
        scanf("%s %d %d %d %d", alice[i].name, &alice[i].atk, &alice[i].hp, &alice[i].spk, &alice[i].a);
    }
    for (int i = 0; i < n; i++) {
        scanf("%s %d %d %d %d", bob[i].name, &bob[i].atk, &bob[i].hp, &bob[i].spk, &bob[i].a);
    }

    int spkDurationAlice = 0, spkDurationBob = 0;
    int aliceIndex = 0, bobIndex = 0;
    int atkCounterAlice = 1, atkCounterBob = 1;

    while (aliceIndex != -1 && bobIndex != -1) {
        // Alice attacks Bob
        if (bobIndex != -1) {
            specialAttack(&alice[aliceIndex], &bob[bobIndex], &spkDurationAlice);
            normalAttack(&alice[aliceIndex], &bob[bobIndex]);

            if (atkCounterAlice == k) {
                spkDurationAlice += alice[aliceIndex].a;
                atkCounterAlice = 1;
            } else {
                atkCounterAlice++;
            }
            updateField(bob, &bobIndex, n);
        }

        // Bob attacks Alice
        if (aliceIndex != -1) {
            specialAttack(&bob[bobIndex], &alice[aliceIndex], &spkDurationBob);
            normalAttack(&bob[bobIndex], &alice[aliceIndex]);

            if (atkCounterBob == k) {
                spkDurationBob += bob[bobIndex].a;
                atkCounterBob = 1;
            } else {
                atkCounterBob++;
            }
            updateField(alice, &aliceIndex, n);
        }
    }

    // Output results
    if (aliceIndex == -1) {
        printf("Bob\n");
        for (int i = bobIndex; i < n; i++) {
            if (bob[i].hp > 0) {
                printf("%s %d %d\n", bob[i].name, bob[i].atk, bob[i].hp);
            }
        }
    } else {
        printf("Alice\n");
        for (int i = aliceIndex; i < n; i++) {
            if (alice[i].hp > 0) {
                printf("%s %d %d\n", alice[i].name, alice[i].atk, alice[i].hp);
            }
        }
    }

    return 0;
}
