#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int n, k;

typedef struct Pekomon {
    char name[21];
    int atk;
    int hp;
    int spk;
    int a;

    int original_atk;   // 原始攻擊力
    int movable;        // 是否能行動
    int left_time[6];   // 各異常狀態的剩餘持續時間
} Pekomon;

typedef struct Player {
    Pekomon* pekos;
    int cur_idx;     // 當前 Pekomon 的索引
    int attack_count; // 用於計算是否觸發特殊攻擊
} Player;

// 套用異常狀態效果
void ApplySpk(Player* player) {
    Pekomon* peko = &player->pekos[player->cur_idx];

    for (int i = 1; i <= 5; i++) {
        if (peko->left_time[i] > 0) {
            peko->left_time[i]--;

            if (i == 1) { // Poisonous: HP 減半
                peko->hp = (int)ceil(peko->hp / 2.0);
            } else if (i == 2) { // Sleep: 無法行動
                peko->movable = 0;
            } else if (i == 3) { // Exhausted: 攻擊力減半
                peko->atk = (int)ceil(peko->original_atk / 2.0);
            } else if (i == 4) { // Paralysis: HP 減半且無法行動
                peko->hp = (int)ceil(peko->hp / 2.0);
                peko->movable = 0;
            } else if (i == 5) { // Dead: 被移除
                peko->hp = 0;
            }
        }
    }

    if (peko->left_time[3] == 0) { // Exhausted 狀態結束
        peko->atk = peko->original_atk;
    }
    if (peko->left_time[2] == 0 && peko->left_time[4] == 0) { // Sleep 或 Paralysis 狀態結束
        peko->movable = 1;
    }
}

// 執行攻擊並返回攻擊信息
typedef struct AtkInfo {
    int power;
    int spk_id;
    int duration;
} AtkInfo;

AtkInfo Attack(Player* player) {
    Pekomon* peko = &player->pekos[player->cur_idx];
    AtkInfo ret = {0, 0, 0};

    player->attack_count++;
    if (player->attack_count % k == 0) { // 特殊攻擊
        ret.power = peko->atk;
        ret.spk_id = peko->spk;
        ret.duration = peko->a;
    } else { // 普通攻擊
        ret.power = peko->atk;
        ret.spk_id = 0;
        ret.duration = 0;
    }

    return ret;
}

// 防禦，處理傷害與異常狀態
void Defense(Player* player, AtkInfo* info) {
    Pekomon* peko = &player->pekos[player->cur_idx];

    peko->hp -= info->power;
    if (info->spk_id > 0 && peko->hp > 0) { // 若寶可夢未死亡，套用異常狀態
        peko->left_time[info->spk_id] += info->duration;
    }
}

// 切換到下一個存活的 Pekomon
int NextPekomon(Player* player) {
    int* cur_idx = &player->cur_idx;

    if (player->pekos[*cur_idx].hp > 0) return 0; // 當前 Pekomon 存活

    for (int i = *cur_idx + 1; i < n; i++) {
        if (player->pekos[i].hp > 0) {
            *cur_idx = i;
            return 1; // 成功切換
        }
    }

    return -1; // 沒有存活的 Pekomon
}

// 主函數
signed main() {
    scanf("%d %d", &n, &k);

    Player players[2];
    for (int i = 0; i < 2; ++i) {
        players[i].pekos = calloc(n, sizeof(Pekomon));
        players[i].cur_idx = 0;
        players[i].attack_count = 0;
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

        printf("turn%d:\n", turn);
        printf("apply the special effects, if any\n");

        ApplySpk(&players[attacker]);
        ApplySpk(&players[defender]);

        if (NextPekomon(&players[attacker]) == -1) {
            win = defender;
            break;
        }

        if (players[attacker].pekos[players[attacker].cur_idx].hp <= 0) {
            printf("summon new pekomon %s\n", players[attacker].pekos[players[attacker].cur_idx].name);
            continue;
        }

        if (players[attacker].pekos[players[attacker].cur_idx].movable == 0) {
            continue;
        }

        AtkInfo info = Attack(&players[attacker]);
        Defense(&players[defender], &info);

        if (NextPekomon(&players[defender]) == -1) {
            win = attacker;
            break;
        }

        Pekomon* atk_peko = &players[attacker].pekos[players[attacker].cur_idx];
        Pekomon* def_peko = &players[defender].pekos[players[defender].cur_idx];

        printf("%s attacks %s\n", atk_peko->name, def_peko->name);
        printf("%s: hp: %d atk: %d\n", atk_peko->name, atk_peko->hp, atk_peko->atk);
        printf("%s: hp: %d atk: %d\n", def_peko->name, def_peko->hp, def_peko->atk);
    }

    if (win == 0) printf("Alice\n");
    else printf("Bob\n");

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