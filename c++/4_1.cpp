#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int n, m;
vector<int> a;        // 原始資料
vector<int> tar;      // 目標分段總和

// 檢查一個排列是否可以插入 m-1 個 divider 使每段總和為 tar[i]
bool is_valid_partition(const vector<int>& perm) {
    int len = perm.size();
    if (len < m) return false; // 不夠分 m 段

    vector<int> idx;
    // 從 len-1 個空格中挑出 m-1 個 divider 插入位置
    // 比如 perm = [1,2,3,4], m=2 → 在 3 個位置挑 1 個 divider: C(3,1)
    vector<bool> mask(len - 1, false);
    for (int i = 0; i < m - 1; ++i) mask[i] = true;
    do {
        vector<int> cuts;
        cuts.push_back(0);
        for (int i = 0; i < len - 1; ++i) {
            if (mask[i]) cuts.push_back(i + 1);
        }
        cuts.push_back(len);

        bool valid = true;
        for (int i = 0; i < m; ++i) {
            int sum = 0;
            for (int j = cuts[i]; j < cuts[i + 1]; ++j) {
                sum += perm[j];
            }
            if (sum != tar[i]) {
                valid = false;
                break;
            }
        }
        if (valid) return true;
    } while (prev_permutation(mask.begin(), mask.end()));
    return false;
}

int main() {
    cin >> n >> m;
    a.resize(n);
    tar.resize(m);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) cin >> tar[i];

    int total = 0;
    // 枚舉所有非空子多重集合（用 bitmask）
    for (int mask = 1; mask < (1 << n); ++mask) {
        vector<int> subset;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) subset.push_back(a[i]);
        }

        // 對 subset 做排列（要處理重複元素）
        sort(subset.begin(), subset.end());
        do {
            if (is_valid_partition(subset)) {
                total++;
            }
        } while (next_permutation(subset.begin(), subset.end()));
    }

    cout << total << endl;
    return 0;
}
