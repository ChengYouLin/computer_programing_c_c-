#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>

using namespace std;

const long long INF = 1e18;

int n, m, s, t;
vector< vector< pair<int, int> > > adj;
vector< vector< long long > > dis;
vector< vector< vector< int > > > parents;
vector< vector< vector< int > > > all_paths;

void backtrack(int node, int parity, vector< int > & path) {
    path.push_back(node);
    if (node == s) {
        vector< int > temp = path;
        reverse(temp.begin(), temp.end());
        all_paths[parity].push_back(temp);
    } else {
        for (size_t i = 0; i < parents[node][parity].size(); ++i) {
            int prev = parents[node][parity][i];
            backtrack(prev, 1 - parity, path);
        }
    }
    path.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m >> s >> t;
    s--; t--;

    adj.assign(n, vector< pair<int, int> >());
    dis.assign(n, vector< long long >(2, INF));
    parents.assign(n, vector< vector< int > >(2));
    all_paths.assign(2, vector< vector< int > >());

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        adj[u].push_back(make_pair(v, w));
    }

    typedef pair< long long, pair< int, int > > State;
    priority_queue< State, vector< State >, greater< State > > pq;
    dis[s][0] = 0;
    pq.push(make_pair(0LL, make_pair(s, 0)));

    while (!pq.empty()) {
        State curr = pq.top(); pq.pop();
        long long d = curr.first;
        int x = curr.second.first;
        int parity = curr.second.second;

        if (d > dis[x][parity]) continue;

        for (size_t i = 0; i < adj[x].size(); ++i) {
            int y = adj[x][i].first;
            int w = adj[x][i].second;
            int next_parity = 1 - parity;
            if (dis[y][next_parity] > d + w) {
                dis[y][next_parity] = d + w;
                pq.push(make_pair(dis[y][next_parity], make_pair(y, next_parity)));
                parents[y][next_parity].clear();
                parents[y][next_parity].push_back(x);
            } else if (dis[y][next_parity] == d + w) {
                parents[y][next_parity].push_back(x);
            }
        }
    }

    if (dis[t][0] == INF) cout << "-1 ";
    else cout << dis[t][0] << " ";

    if (dis[t][1] == INF) cout << "-1\n";
    else cout << dis[t][1] << "\n";

    vector< int > path;
    if (dis[t][0] != INF) backtrack(t, 0, path);
    if (dis[t][1] != INF) backtrack(t, 1, path);

    for (int p = 0; p < 2; ++p) {
        if (all_paths[p].empty()) continue;
        cout << "Paths with " << (p == 0 ? "even" : "odd") << " number of edges:" << "\n";
        for (size_t i = 0; i < all_paths[p].size(); ++i) {
            for (size_t j = 0; j < all_paths[p][i].size(); ++j) {
                cout << all_paths[p][i][j] + 1 << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}
