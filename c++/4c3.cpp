#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

typedef long long ll;

int n, m;
int a[20];
vector<int> tar;
ll total = 0;
ll fact[18];
vector<int> sum;      
vector<int> popcnt;    
vector<ll> perm;       

void precompute() {
    fact[0] = 1;
    for (int i = 1; i <= 17; ++i) fact[i] = fact[i - 1] * i;

    int N = 1 << n;
    sum.assign(N, 0);
    popcnt.assign(N, 0);
    perm.assign(N, 0);

    for (int mask = 1; mask < N; ++mask) {
        int last = __builtin_ctz(mask);  
        int prev = mask ^ (1 << last);
        sum[mask] = sum[prev] + a[last];
        popcnt[mask] = popcnt[prev] + 1;
        perm[mask] = fact[popcnt[mask]]; 
    }
}

void optimize_m1() {
    int N = 1 << n;
    for (int mask = 1; mask < N; ++mask)
        if (sum[mask] == tar[0])
            total += perm[mask];
}

void optimize_m2() {
    int N = 1 << n;
    int full_mask = N - 1;
    for (int mask = 1; mask < full_mask; ++mask) {
        if (sum[mask] != tar[0]) continue;

        int rest = full_mask ^ mask;
        for (int sub = rest; sub; sub = (sub - 1) & rest) {
            if (sum[sub] == tar[1]) {
                total += perm[mask] * perm[sub];
            }
        }
    }
}

void solve() {
    precompute();
    if (m == 1)
        optimize_m1();
    else
        optimize_m2();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 0; i < n; ++i) cin >> a[i];
    tar.resize(m);
    for (int i = 0; i < m; ++i) cin >> tar[i];

    solve();
    cout << total << '\n';
    return 0;
}
