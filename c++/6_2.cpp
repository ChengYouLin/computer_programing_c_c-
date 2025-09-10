#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int calcWinCount(const vector<pair<int, int> >& teamList) {
    int numPlayers = teamList.size();
    int winCount = 0;

    for (int atk = 0; atk < numPlayers; ++atk) {
        for (int def = 0; def < numPlayers; ++def) {
            if (atk == def) continue;

            int atkSoldier1 = teamList[atk].first;
            int atkSoldier2 = teamList[atk].second;
            int defSoldier1 = teamList[def].first;
            int defSoldier2 = teamList[def].second;

            // 兩種攻擊方式的判斷（對應 defender 的兩個士兵順序）
            bool normalAttack = (atkSoldier1 >= defSoldier1) && (atkSoldier2 >= defSoldier2);
            bool crossAttack = (atkSoldier1 >= defSoldier2) && (atkSoldier2 >= defSoldier1);

            if (normalAttack || crossAttack) {
                winCount++;
            }
        }
    }

    return winCount;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<pair<int, int> > soldierLevels(n);
    for (int i = 0; i < n; ++i) {
        cin >> soldierLevels[i].first >> soldierLevels[i].second;
    }

    int ans = calcWinCount(soldierLevels);
    cout << ans << '\n';

    return 0;
}
