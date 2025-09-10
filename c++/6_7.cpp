#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

typedef pair<int, int> pii;

const int MAXN = 1000005;

struct BIT {
    int tree[MAXN];

    void init(int n) {
        for (int i = 0; i <= n; ++i) tree[i] = 0;
    }

    void update(int x, int v) {
        while (x < MAXN) {
            tree[x] += v;
            x += x & -x;
        }
    }

    int query(int x) {
        int res = 0;
        while (x > 0) {
            res += tree[x];
            x -= x & -x;
        }
        return res;
    }
};

int compress(vector<int>& coords, map<int, int>& coord2id) {
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    for (int i = 0; i < coords.size(); ++i) {
        coord2id[coords[i]] = i + 1; 
    }
    return coords.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<pii> players(n);
    vector<int> hi_all, lo_all;
    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        if (a < b) swap(a, b);
        players[i] = make_pair(a, b);
        hi_all.push_back(a);
        lo_all.push_back(b);
    }

    map<int, int> hi2id, lo2id;
    compress(hi_all, hi2id);
    compress(lo_all, lo2id);

    for (int i = 0; i < n; ++i) {
        players[i].first = hi2id[players[i].first];
        players[i].second = lo2id[players[i].second];
    }

    sort(players.begin(), players.end());

    BIT bit;
    bit.init(lo_all.size());

    long long result = 0;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && players[j] == players[i]) ++j;

        int lo_id = players[i].second;
        result += (long long)bit.query(lo_id) * (j - i); 
        result += (long long)(j - i) * (j - i - 1);

        bit.update(lo_id, j - i);
        i = j;
    }

    cout << result << "\n";
    return 0;
}
