#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef pair<int, int> pii;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<pii> players(n);
    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        if (a < b) swap(a, b); 
        players[i] = make_pair(a, b); 
    }

    int winCount = 0;

    for (int i = 0; i < n; ++i) {
        int a1 = players[i].first;
        int a2 = players[i].second;

        for (int j = 0; j < n; ++j) {
            if (i == j) continue;

            int d1 = players[j].first;
            int d2 = players[j].second;

            if ((a1 >= d1 && a2 >= d2) || (a1 >= d2 && a2 >= d1)) {
                winCount++;
            }
        }
    }

    cout << winCount << '\n';
    return 0;
}