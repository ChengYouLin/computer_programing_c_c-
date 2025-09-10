#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, m;
vector<int> a, tar;
long long ans = 0;

long long factorial(int x) {
    long long res = 1;
    for (int i = 2; i <= x; i++) res *= i;
    return res;
}

// 計算分段的 permutation 數量（以 m == 2 為例）
void process(const vector<int>& values) {
    int k = values.size();
    if (k < m) return;

    vector<int> prefix(k + 1, 0);
    for (int i = 0; i < k; i++) {
        prefix[i + 1] = prefix[i] + values[i];
    }

    if (m == 1) {
        if (prefix[k] == tar[0]) {
            ans += factorial(k); // 所有排列都合法
        }
    }
    else if (m == 2) {
        for (int cut = 1; cut < k; cut++) {
            int left = prefix[cut];
            int right = prefix[k] - prefix[cut];
            if (left == tar[0] && right == tar[1]) {
                ans += factorial(cut) * factorial(k - cut);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    a.resize(n);
    tar.resize(m);

    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> tar[i];

    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> values;
        int sum = 0;

        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                values.push_back(a[i]);
                sum += a[i];
            }
        }

        if (values.size() < m) continue;

        int target_sum = (m == 1) ? tar[0] : tar[0] + tar[1];
        if (sum != target_sum) continue;

        sort(values.begin(), values.end()); // 為了接下來的 next_permutation

        do {
            process(values);
        } while (next_permutation(values.begin(), values.end()));

        // 這邊不用再用 indices，因為值不同位置已經處理過 permutation 了
        // 透過 values + next_permutation，就保證所有 index-based permutation 都被覆蓋
        // 並且不會誤去重（因為 index 是唯一的）
    }

    cout << ans << endl;
    return 0;
}
