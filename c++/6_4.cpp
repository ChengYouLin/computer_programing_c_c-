#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

const int MAX_LV = 10005;
int cnt[MAX_LV][MAX_LV]; // 原始矩陣
int psum[MAX_LV][MAX_LV]; // 前綴和

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<pair<int, int>> players(n);

    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b); // 先排序：小在前
        players[i] = {a, b};
        cnt[a][b]++;
    }

    // 二維前綴和
    for (int i = 0; i < MAX_LV; ++i) {
        for (int j = 0; j < MAX_LV; ++j) {
            psum[i][j] = cnt[i][j];
            if (i > 0) psum[i][j] += psum[i-1][j];
            if (j > 0) psum[i][j] += psum[i][j-1];
            if (i > 0 && j > 0) psum[i][j] -= psum[i-1][j-1];
        }
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int x = players[i].first;
        int y = players[i].second;

        // 查詢比 (x, y) 小或等的總數
        int total = psum[x][y];

        // 扣掉自己
        total -= 1;

        ans += total;
    }

    cout << ans << '\n';
    return 0;
}
