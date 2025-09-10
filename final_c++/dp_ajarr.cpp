#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> a;
    a.push_back(3);
    a.push_back(2);
    a.push_back(7);
    a.push_back(10);  // 可以改成任何你想測試的資料
    int n = a.size();

    if (n == 0) {
        cout << "0\n";
        return 0;
    } else if (n == 1) {
        cout << a[0] << '\n';
        return 0;
    }

    vector<int> dp(n);
    dp[0] = a[0];
    dp[1] = max(a[0], a[1]);

    for (int i = 2; i < n; ++i) {
        dp[i] = max(dp[i - 1], dp[i - 2] + a[i]);
    }

    cout << "✅ 最大不相鄰總和: " << dp[n - 1] << '\n';
    return 0;
}
