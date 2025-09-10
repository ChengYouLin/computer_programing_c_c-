#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long k;
        cin >> n >> k;
        vector<long long> dp(k + 1, 0);

        for (int i = 0; i < n; ++i) {
            long long s, h, c;
            cin >> s >> h >> c;

            if (c == -1) {
                for (long long j = s; j <= k; ++j) {
                    dp[j] = max(dp[j], dp[j - s] + h);
                }
            } else {
                long long amount = c;
                for (long long b = 1; amount > 0; b <<= 1) {
                    long long take = min(b, amount);
                    long long total_s = take * s;
                    long long total_h = take * h;

                    for (long long j = k; j >= total_s; --j) {
                        dp[j] = max(dp[j], dp[j - total_s] + total_h);
                    }
                    amount -= take;
                }
            }
        }

        // 輸出最大 happiness
        cout << *max_element(dp.begin(), dp.end()) << '\n';
    }

    return 0;
}
