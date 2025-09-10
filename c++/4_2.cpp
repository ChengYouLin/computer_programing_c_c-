#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;

int n, m;
vector<int> a, tar;
long long answer = 0;

// 給定 permutation，嘗試所有合法切割點
bool isValid(const vector<int>& p) {
    int len = p.size();
    if (len < m) return false;

    // 要從 len-1 個空隙中選出 m-1 個切割點
    vector<int> cut(len - 1, 0);
    for (int i = 0; i < m - 1; ++i) cut[i] = 1;
    sort(cut.begin(), cut.end());

    do {
        vector<int> sums;
        int cur = p[0];
        for (int i = 1, j = 0; i < len; ++i, ++j) {
            if (cut[j]) {
                sums.push_back(cur);
                cur = p[i];
            } else {
                cur += p[i];
            }
        }
        sums.push_back(cur);
        if (sums == tar) return true;
    } while (next_permutation(cut.begin(), cut.end()));

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    tar.resize(m);
    for (int i = 0; i < m; ++i) cin >> tar[i];

    int total = 1 << n;

    for (int mask = 1; mask < total; ++mask) {
        vector<int> subset;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                subset.push_back(a[i]);
            }
        }

        if (subset.size() < m) continue;

        sort(subset.begin(), subset.end());
        set<vector<int> > seen;

        do {
            if (seen.insert(subset).second) {
                if (isValid(subset)) {
                    ++answer;
                }
            }
        } while (next_permutation(subset.begin(), subset.end()));
    }

    cout << answer << '\n';
    return 0;
}
