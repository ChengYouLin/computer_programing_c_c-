#include <iostream>
#include <algorithm>
using namespace std;

int n, m;
int a[20], tar[2];
int total = 0;

bool check_valid_m1(int subset[], int len) {
    int sum = 0;
    for (int i = 0; i < len; ++i) sum += a[subset[i]];
    return sum == tar[0];
}

bool check_valid_m2(int subset[], int len) {
    int perm[17];
    for (int i = 0; i < len; ++i) perm[i] = subset[i];
    sort(perm, perm + len);
    do {
        int prefix[18] = {0};
        for (int i = 0; i < len; ++i)
            prefix[i + 1] = prefix[i] + a[perm[i]];

        for (int cut = 1; cut < len; ++cut) {
            int sum1 = prefix[cut];
            int sum2 = prefix[len] - prefix[cut];
            if (sum1 == tar[0] && sum2 == tar[1]) {
                total++;
                break; 
            }
        }
    } while (next_permutation(perm, perm + len));
    return false;
}

void solve() {
    int subset[17];

    for (int mask = 1; mask < (1 << n); ++mask) {
        int len = 0;
        int sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                subset[len++] = i;
                sum += a[i];
            }
        }
        if (len < m) continue;

        if (m == 1) {
            if (sum == tar[0]) {
                int fact = 1;
                for (int i = 2; i <= len; ++i) fact *= i;
                total += fact;
            }
        }
        else if (m == 2) {
            check_valid_m2(subset, len);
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
