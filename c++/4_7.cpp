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

bool check_valid_m2(const vector<int>& subset) {
    vector<int> perm = subset;
    sort(perm.begin(), perm.end());
    int len = perm.size();

    int count = 0;
    do {
        int sum1 = 0;
        for (int i = 0; i < len - 1; ++i) {
            sum1 += a[perm[i]];
            int sum2 = 0;
            for (int j = i + 1; j < len; ++j)
                sum2 += a[perm[j]];
            if (sum1 == tar[0] && sum2 == tar[1]) {
                count++;
                break; 
            }
        }
    } while (next_permutation(perm.begin(), perm.end()));

    total += count;
    return false;
}

void solve() {
    precompute_factorial();
    vector<int> subset;

    for (int mask = 1; mask < (1 << n); ++mask) {
        subset.clear();
        int sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) {
                subset.push_back(i);
                sum += a[i];
            }

        int len = subset.size();
        if (len < m) continue;

        if (m == 1) {
            if (sum == tar[0]) {
                total += fact[len];
            }
        } else if (m == 2) {
            if (sum != tar[0] + tar[1]) continue;
            check_valid_m2(subset);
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
