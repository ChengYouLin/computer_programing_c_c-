#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int n, k;
typedef struct Pekomon {
    char name[21];
    int atk;
    int hp;
    int spk;
    int a;

    int nth;               // Track attack count
    int original_atk;      // Store original attack value
    int movable;           // 1 if the Pekomon can act, 0 otherwise
    int left_time[6];      // Remaining duration for statuses
} Pekomon;

typedef struct Player {
    Pekomon* pekos;
    int cur_idx; // 現在是該角色的第幾隻
} Player;

void ApplySpk(Player* player) {
    Pekomon* peko = &player->pekos[player->cur_idx];

    // 重置攻擊力被減半的問題
    if (peko->left_time[3] == 0) {
        peko->atk = peko->original_atk;
    }

    // 重置暫停攻擊的問題
    if (peko->left_time[2] == 0 && peko->left_time[4] == 0) {
        peko->movable = 1;
    }

    // Apply abnormal statuses
    for (int i = 1; i <= 5; ++i) {
        if (peko->left_time[i] > 0) {
            switch (i) {
                case 1: // Poisonous
                    peko->hp = (peko->hp + 1) / 2;
                    break;
                case 2: // Sleep
                    peko->movable = 0;
                    break;
                case 3: // Exhausted
                    peko->atk = (peko->original_atk + 1) / 2;
                    break;
                case 4: // Paralysis
                    peko->hp = (peko->hp + 1) / 2;
                    peko->movable = 0;
                    break;
                case 5: // Dead
                    peko->hp = 0;
                    break;
            }
            --peko->left_time[i];
        }
    }

}

typedef struct AtkInfo {
    int power;
    int spk_id;
    int duration;
} AtkInfo;

AtkInfo Attack(Player* player) {
    Pekomon* peko = &player->pekos[player->cur_idx];

    AtkInfo ret = {0, 0, 0};
    if (peko->movable) {
        ++peko->nth;
        if (peko->nth % k == 0) { // Special attack
            ret.power = peko->atk;
            ret.spk_id = peko->spk;
            ret.duration = peko->a;
        } else { // Normal attack
            ret.power = peko->atk;
        }
    }
    return ret;
}

void Defense(Player* player, AtkInfo* info) {
    Pekomon* peko = &player->pekos[player->cur_idx];

    if (peko->hp > 0) {
        peko->hp -= info->power;
        if (peko->hp <= 0) {
            peko->hp = 0;
            return;
        }

        if (info->spk_id > 0) {
            peko->left_time[info->spk_id] = info->duration + peko->left_time[info->spk_id];
        }
    }
}

int NextPekomon(Player* player) {
    int* cur_idx = &player->cur_idx;
    Pekomon* peko = &player->pekos[*cur_idx];

    if (peko->hp > 0) {
        return 0; // Current Pekomon is still alive
    }

    for (int i = *cur_idx + 1; i < n; ++i) {
        if (player->pekos[i].hp > 0) {
            *cur_idx = i;
            return 1; // 找下一隻寶可夢（如果還有）
        }
    }

    return -1; 
}

signed main() {
    scanf("%d %d", &n, &k);

    Player players[2];
    for (int i = 0; i < 2; ++i) {
        players[i].pekos = calloc(n, sizeof(Pekomon));
        players[i].cur_idx = 0;
        for (int j = 0; j < n; ++j) {
            Pekomon* peko = &players[i].pekos[j];
            scanf("%s %d %d %d %d", peko->name, &peko->atk, &peko->hp, &peko->spk, &peko->a);
            peko->original_atk = peko->atk;
            peko->movable = 1;
            memset(peko->left_time, 0, sizeof(peko->left_time));
        }
    }

    int win;
    for (int turn = 0;; ++turn) {
        int attacker = turn % 2;
        int defender = 1 - attacker;

        ApplySpk(&players[0]);
        ApplySpk(&players[1]);


        int state = NextPekomon(&players[attacker]);


        if (state == 0) {
            // 當前寶可夢存活並可行動，進行攻擊
            AtkInfo info = Attack(&players[attacker]);
            Defense(&players[defender], &info);
        } else if (state == 1) {
            // 當前寶可夢死亡，成功召喚新寶可夢，直接結束該回合
            continue;
        } else {
            // 當前玩家所有寶可夢死亡，遊戲結束
            win = defender;
            break;
        }

        //AtkInfo info = Attack(&players[attacker]);
        //Defense(&players[defender], &info);
        /*
                       printf("------\n");
        printf("Round: %d\n", turn);
        printf("------\n");
        if(attacker == 0)
            printf("TURN : Alice\n");
        else
            printf("TURN : Bob\n");

        printf("A: %s HP: %d\n", players[0].pekos[players[0].cur_idx].name, players[0].pekos[players[0].cur_idx].hp);
        printf("B: %s HP: %d\n", players[1].pekos[players[1].cur_idx].name, players[1].pekos[players[1].cur_idx].hp);
        */
        
    }

    if (win == 0) {
        printf("Alice\n");
    } else {
        printf("Bob\n");
    }

    for (int i = players[win].cur_idx; i < n; ++i) {
        Pekomon* peko = &players[win].pekos[i];
        if (peko->hp > 0) {
            printf("%s %d %d\n", peko->name, peko->atk, peko->hp);
        }
    }

    free(players[0].pekos);
    free(players[1].pekos);
    return 0;
}
