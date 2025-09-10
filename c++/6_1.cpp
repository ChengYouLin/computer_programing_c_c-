#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Player {
    int l1, l2;  
};

bool compare(Player a, Player b) {
    if (a.l1 == b.l1) return a.l2 > b.l2;  
    return a.l1 > b.l1; 
}

int countWinningPlays(vector<Player>& players) {
    int n = players.size();
    int count = 0;

    sort(players.begin(), players.end(), compare);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue; 

            if (players[i].l1 >= players[j].l1 && players[i].l2 >= players[j].l2) {
                count++;
            }
        }
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;

    vector<Player> players(n);
    for (int i = 0; i < n; i++) {
        cin >> players[i].l1 >> players[i].l2;
    }

    cout << countWinningPlays(players) << endl;

    return 0;
}
