#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

const long long INF = 1e18;


//5 6
//1 2 2
//2 3 3
//1 4 4
//4 3 1
//3 5 5
//2 5 10
//1 3 5

//10


//最後一列 1 3 5 表示：
//起點為城市 1
//必須經過城市 3
//終點為城市 5

// 單源 Dijkstra：回傳 s → t 的最短距離
long long dijkstra(int s, int t, const vector<vector<pair<int, int> > > &adj) {
    int n = adj.size();
    vector<long long> dist(n, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int> >, greater<pair<long long, int> > > pq;

    dist[s] = 0;
    pq.push(make_pair(0LL, s));

    while (!pq.empty()) {
        pair<long long, int> curr = pq.top(); pq.pop();
        long long d = curr.first;
        int u = curr.second;

        if (d > dist[u]) continue;

        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;

            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    return dist[t];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int> > > adj(n);

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        adj[u].push_back(make_pair(v, w));
        // 若是無向圖，這行也要打開
        // adj[v].push_back(make_pair(u, w));
    }

    int s, x, t;
    cin >> s >> x >> t;  // 起點 s，必經點 x，終點 t
    s--; x--; t--;

    long long d1 = dijkstra(s, x, adj);
    long long d2 = dijkstra(x, t, adj);

    if (d1 == INF || d2 == INF) cout << -1 << '\n';
    else cout << (d1 + d2) << '\n';

    return 0;
}
