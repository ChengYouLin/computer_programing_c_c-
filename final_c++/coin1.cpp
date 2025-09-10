#include <ios>
#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, W;
    cin >> n >> W;
    //input:
    // 3 9
    // 2 3 5
    //output:
    // 8 3
    
    //weight == value
    vector<int> value(n);
    for (int i = 0; i < n; ++i) {
        cin >> value[i];
    }

    // dp[i] 表示金額 i 的「不同排列方式」數量
    vector<int> dp(W + 1, 0);
    dp[0] = 1;

    // 外層是金額 → 統計「不同排列方式」
    for (int i = 1; i <= W; ++i) {

        for(int j = 0; j < n; ++j) {
            if (i - value[j] >= 0) {
                dp[i] = (dp[i] + dp[i - value[j]]) % MOD;
            }
        }

    }

    // 輸出金額 W 的「不同排列方式」數量
    cout << dp[W] << endl;

    // 重置 dp 陣列，準備計算「不同組合方式」
    dp.assign(W + 1, 0);
    dp[0] = 1;

    // 外層是物品 → 統計「不同組合方式」
    for (int j = 0; j < n; ++j) {
        for (int i = value[j]; i <= W; ++i) {
            dp[i] = (dp[i] + dp[i - value[j]]) % MOD;
        }
    }
    // 輸出金額 W 的「不同組合方式」數量
    cout << dp[W] << endl;

}
