#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, m;
int a[20], tar[2];
int total = 0;
int fact[18];

void precompute_factorial() {
    fact[0] = 1;
    for (int i = 1; i <= 17; ++i)
        fact[i] = fact[i - 1] * i;
}

bool check_valid_m2(const vector<int>& perm) {
    int len = perm.size();
    for (int i = 1; i < len; ++i) {
        int sum1 = 0;
        for (int j = 0; j < i; ++j)
            sum1 += a[perm[j]];
        int sum2 = 0;
        for (int j = i; j < len; ++j)
            sum2 += a[perm[j]];
        if (sum1 == tar[0] && sum2 == tar[1])
            return true;
    }
    return false;
}

void solve() {
    precompute_factorial();

    for (int mask = 1; mask < (1 << n); ++mask) {
        vector<int> subset;
        int sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) {
                subset.push_back(i); // 使用 index 作為元素辨識
                sum += a[i];
            }

        if ((int)subset.size() < m) continue;
        if (m == 1) {
            if (sum == tar[0])
                total += fact[subset.size()];
        } else if (m == 2) {
            if (sum != tar[0] + tar[1]) continue;
            sort(subset.begin(), subset.end());
            do {
                if (check_valid_m2(subset))
                    ++total;
            } while (next_permutation(subset.begin(), subset.end()));
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) cin >> tar[i];
    solve();
    cout << total << '\n';
    return 0;
}
