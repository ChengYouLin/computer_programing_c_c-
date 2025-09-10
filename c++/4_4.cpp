#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, m;
vector<int> a;     
vector<int> tar; 
int ans = 0;     

bool is_valid(vector<int>& perm) {
    int len = perm.size();

    // purnning
    vector<int> prefix(len + 1, 0); 

    for (int i = 0; i < len; i++) {
        prefix[i + 1] = prefix[i] + perm[i];
    }

    if (m == 1) {
        return prefix[len] == tar[0];
    }

    if (m == 2) {
        for (int i = 1; i < len; i++) {
            int sum1 = prefix[i];
            int sum2 = prefix[len] - prefix[i];
            if (sum1 == tar[0] && sum2 == tar[1]) return true;
        }
    }

    return false;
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
        vector<int> indices;
        int subset_sum = 0;

        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                indices.push_back(i);
                subset_sum += a[i];
            }
        }

        if (indices.size() < m) continue;

        int target_sum = (m == 1) ? tar[0] : tar[0] + tar[1];
        if (subset_sum != target_sum) continue;
        
        sort(indices.begin(), indices.end());
        do {
            vector<int> perm;
            for (int i = 0; i < indices.size(); i++) {
                perm.push_back(a[indices[i]]);
            }
            if (is_valid(perm)) {
                ans++;
            }
        } while (next_permutation(indices.begin(), indices.end()));
    }
    cout << ans << endl;
    return 0;
}
