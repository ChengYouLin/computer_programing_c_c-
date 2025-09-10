#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

bool compare(const vector<int> &a, const vector<int> &b) { 
    return a[0] < b[0]; 
}

int main() {


    int m;
    cin >> m;

    vector<vector<int> > votes(m, vector<int>(2));
    for (int i = 0; i < m; ++i) {
        cin >> votes[i][0];
        votes[i][1] = i; 
    }

    stable_sort(votes.begin(), votes.end(), compare);

    int minLen = m + 1;  

    for (int i = 1; i < m; ++i) {
        if (votes[i][0] == votes[i - 1][0]) {  
            int len = votes[i][1] - votes[i - 1][1] + 1;
            minLen = min(minLen, len);
        }
    }

    if (minLen == m + 1)
        cout << "-1\n"; 
    else
        cout << minLen << "\n";

    return 0;
}
