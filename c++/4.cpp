#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, m;
vector<int> a, tar;
long long total = 0;

bool isValidPartition(const vector<int>& perm) {
    int idx = 0;
    int currentSum = 0;
    for (int i = 0; i < m; ++i) {
        currentSum = 0;
        while (idx < perm.size() && currentSum < tar[i]) {
            currentSum += perm[idx++];
        }
        if (currentSum != tar[i]) return false;
    }
    return idx == perm.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    tar.resize(m);
    for (int i = 0; i < m; ++i) cin >> tar[i];

    int maxMask = 1 << n;

    for (int mask = 1; mask < maxMask; ++mask) {
        vector<int> subset;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) subset.push_back(a[i]);
        }

        sort(subset.begin(), subset.end());
        do {
            if (subset.size() < m) continue;
            if (isValidPartition(subset)) {
                ++total;
            }
        } while (next_permutation(subset.begin(), subset.end()));
    }

    cout << total << "\n";
    return 0;
}
