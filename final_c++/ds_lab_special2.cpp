#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <set>
#include <algorithm>

//5 6
//1 2 3
//2 3 4
//1 4 2
//4 3 1
//3 5 6
//2 5 100
//1 5 1 2  // 起點 1，終點 5，必經城市數量 2，不能通過的邊數量 
//3
//2 3

//9

// 最短路徑問題，必須經過特定城市，且排除某些邊


using namespace std;

const long long INF = 1e18;

// 多源 Dijkstra：回傳 s → t 的最短距離，排除一組邊
long long dijkstra(int s, int t, const vector<vector<pair<int, int> > > &adj, const set<pair<int, int> > &banned_edges) {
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

        for (const auto &edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (banned_edges.count(make_pair(u, v))) continue;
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
    }

    int s, t, k, p;
    cin >> s >> t >> k >> p; // 起點、終點、必經城市數量、禁止邊數量
    s--; t--;

    vector<int> must_pass(k);
    for (int i = 0; i < k; ++i) {
        cin >> must_pass[i];
        must_pass[i]--;
    }

    set<pair<int, int> > banned_edges;
    for (int i = 0; i < p; ++i) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        banned_edges.insert(make_pair(u, v));
    }

    // 將必經城市依順序跑 Dijkstra
    long long total_cost = 0;
    vector<int> route;
    route.push_back(s);

    if (!must_pass.empty()) {
        long long seg = dijkstra(s, must_pass[0], adj, banned_edges);
        if (seg == INF) {
            cout << -1 << '\n';
            return 0;
        }
        total_cost += seg;
        for (size_t i = 1; i < must_pass.size(); ++i) {
            seg = dijkstra(must_pass[i - 1], must_pass[i], adj, banned_edges);
            if (seg == INF) {
                cout << -1 << '\n';
                return 0;
            }
            total_cost += seg;
        }
        seg = dijkstra(must_pass.back(), t, adj, banned_edges);
        if (seg == INF) {
            cout << -1 << '\n';
            return 0;
        }
        total_cost += seg;
    } else {
        long long seg = dijkstra(s, t, adj, banned_edges);
        if (seg == INF) {
            cout << -1 << '\n';
            return 0;
        }
        total_cost = seg;
    }

    cout << total_cost << '\n';

    return 0;
}
