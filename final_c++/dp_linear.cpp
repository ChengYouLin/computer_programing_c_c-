#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;


// 將一串數列分成 K 個區段，使得每一區段的總和中，最大的那一個總和最小。

// Linear Partition Problem (Dynamic Programming)
// Given a sequence of numbers, partition it into k parts such that the maximum sum among partitions is minimized

// Construct partition ranges by backtracking through the decision matrix
void construct_partition(const vector<int> & s, const vector< vector<int> > & d, int n, int k) {
    if (k > 0) {
        construct_partition(s, d, d[n][k], k - 1);
        for (int i = d[n][k] + 1; i <= n; ++i) {
            cout << s[i] << " ";
        }
        cout << endl;
    }
}

void partition(const vector<int> & s, int n, int k) {
    vector< vector<int> > m(n + 1, vector<int>(k + 1, 0));
    vector< vector<int> > d(n + 1, vector<int>(k + 1, 0));
    vector<int> p(n + 1, 0);

    // Prefix sums
    for (int i = 1; i <= n; ++i) {
        p[i] = p[i - 1] + s[i];
        m[i][1] = p[i];
    }
    for (int j = 1; j <= k; ++j) {
        m[1][j] = s[1];
    }

    for (int i = 2; i <= n; ++i) {
        for (int j = 2; j <= k; ++j) {
            m[i][j] = INT_MAX;
            for (int x = 1; x < i; ++x) {
                int cost = max(m[x][j - 1], p[i] - p[x]);
                if (m[i][j] > cost) {
                    m[i][j] = cost;
                    d[i][j] = x;
                }
            }
        }
    }

    cout << "M matrix:" << endl;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= k; ++j) {
            cout << m[i][j] << " ";
        }
        cout << endl;
    }

    cout << "D matrix:" << endl;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= k; ++j) {
            cout << d[i][j] << " ";
        }
        cout << endl;
    }

    cout << "Partitioning into " << k << " ranges:" << endl;
    construct_partition(s, d, n, k);
}

int main() {
    // 是以1為基礎！
    // Input sequence s (0-index unused, start from index 1)
    vector<int> s;
    s.push_back(0);
    s.push_back(2);
    s.push_back(4);
    s.push_back(5);
    s.push_back(6);
    s.push_back(3); // length = 5, n = 5
    int n = 5;
    int k = 3; // number of partitions

    partition(s, n, k);

    return 0;
}