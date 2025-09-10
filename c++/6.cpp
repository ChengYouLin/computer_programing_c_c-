#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 資料結構：儲存每位玩家的兩名士兵等級
struct Player {
    int l1, l2;  // 兩名士兵的等級
};

// 排序用的比較函數，根據每位玩家的士兵等級降序排列
bool compare(Player a, Player b) {
    if (a.l1 == b.l1) return a.l2 > b.l2;  // 先比 l1，再比 l2
    return a.l1 > b.l1;  // 主要比較 l1
}

// 主函數，計算所有可能的保證勝利的對戰
int countWinningPlays(vector<Player>& players) {
    int n = players.size();
    int count = 0;

    // 對每位玩家的士兵等級進行排序
    sort(players.begin(), players.end(), compare);

    // 遍歷每一個玩家，對每個其他玩家進行檢查
    for (int i = 0; i < n; i++) {
        // 玩家 pi 與其他玩家 pj 比較
        for (int j = 0; j < n; j++) {
            if (i == j) continue;  // pi 不能與自己對戰

            // 檢查 pi 是否能保證打敗 pj
            if (players[i].l1 >= players[j].l1 && players[i].l2 >= players[j].l2) {
                count++;
            }
        }
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;

    vector<Player> players(n);
    for (int i = 0; i < n; i++) {
        cin >> players[i].l1 >> players[i].l2;
    }

    // 計算並輸出結果
    cout << countWinningPlays(players) << endl;

    return 0;
}
