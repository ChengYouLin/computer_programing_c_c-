#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <unordered_map>
using namespace std;

typedef long long ll;

int n, m;
int a[20];
vector<int> tar;
ll total = 0;
ll fact[18];

void precompute_factorial() {
    fact[0] = 1;
    for (int i = 1; i <= 17; ++i)
        fact[i] = fact[i - 1] * i;
}

ll calc_permutations(const vector<int>& subset) {
    return fact[subset.size()];
}

// bug point
void print_vector(const vector<int>& v, const string& label) {
    cout << label << ": ";
    for (int x : v) cout << x << " ";
    cout << '\n';
}

void optimize_m2(const vector<int>& subset_indices) {
    vector<pair<int, int> > elems;
    for (int idx : subset_indices)
        elems.emplace_back(a[idx], idx);
    
    sort(elems.begin(), elems.end());
    int len = elems.size();

    for (int mask = 1; mask < (1 << len) - 1; ++mask) {  
        vector<int> first_subset, second_subset;
        int sum1 = 0, sum2 = 0;
        for (int i = 0; i < len; ++i) {
            if ((mask >> i) & 1) {
                first_subset.push_back(elems[i].first);
                sum1 += elems[i].first;
            } else {
                second_subset.push_back(elems[i].first);
                sum2 += elems[i].first;
            }
        }
        if (sum1 == tar[0] && sum2 == tar[1]) {
            ll perm1 = calc_permutations(first_subset);
            ll perm2 = calc_permutations(second_subset);
            ll add = perm1 * perm2;

            //cout << "Valid split:\n";
            //print_vector(first_subset, "  First");
            //print_vector(second_subset, "  Second");
            //cout << "  Sum1: " << sum1 << ", Perm1: " << perm1 << '\n';
            //cout << "  Sum2: " << sum2 << ", Perm2: " << perm2 << '\n';
            //cout << "  Total added: " << add << "\n\n";

            total += add;
        }
    }
}

// m = 1
void optimize_m1() {
    for (int mask = 1; mask < (1 << n); ++mask) {
        vector<int> subset;
        int sum = 0;
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1) {
                subset.push_back(a[i]);
                sum += a[i];
            }
        if (sum == tar[0]) {
            ll perm = calc_permutations(subset);
            //print_vector(subset, "Valid m=1 subset");
            //cout << "  Sum: " << sum << ", Perm: " << perm << "\n\n";
            total += perm;
        }
    }
}

void solve() {
    precompute_factorial();
    if (m == 1) {
        optimize_m1();
        return;
    }

    vector<int> subset;
    for (int mask = 1; mask < (1 << n); ++mask) {
        subset.clear();
        int sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) {
                subset.push_back(i);
                sum += a[i];
            }

        if ((int)subset.size() < m) continue;
        if (sum != tar[0] + tar[1]) continue;

        //cout << "Submultiset indices: ";
        //for (int idx : subset) cout << idx << " ";
        //cout << " -> values: ";
        //for (int idx : subset) cout << a[idx] << " ";
        //cout << "\n";

        optimize_m2(subset);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> n >> m;
    for (int i = 0; i < n; ++i) cin >> a[i];
    tar.resize(m);
    for (int i = 0; i < m; ++i) cin >> tar[i];

    solve();
    //cout << "\nFinal total = " << total << '\n';
    cout << total << '\n';

    return 0;
}
