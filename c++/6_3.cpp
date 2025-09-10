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

    vector<pii> defenders = players;
    sort(defenders.begin(), defenders.end());  

    vector<int> maxMin(defenders.size());
    maxMin[0] = defenders[0].second;
    for (int i = 1; i < n; ++i) {
        if (defenders[i].second > maxMin[i - 1])
            maxMin[i] = defenders[i].second;
        else
            maxMin[i] = maxMin[i - 1];
    }

    int winCount = 0;
    for (int i = 0; i < n; ++i) {
        int a1 = players[i].first;  
        int a2 = players[i].second;

        pii target = make_pair(a1, 1000001); 
        int pos = upper_bound(defenders.begin(), defenders.end(), target) - defenders.begin();

        if (pos == 0) continue;

        if (maxMin[pos - 1] <= a2) {
            int selfCount = 0;
            if (players[i].first <= a1 && players[i].second <= a2) {
                selfCount = 1;
            }
            winCount += (pos - selfCount);
        }
    }

    cout << winCount << '\n';
    return 0;
}
