#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

const long long INF = 1e18;

void dijkstra(int n, vector< vector< pair<int, int> > > & adj) {
    vector<long long> dis(n, INF);
    dis[0] = 0;

    priority_queue< pair<long long, int>, vector< pair<long long, int> >, greater< pair<long long, int> > > pq;
    pq.push(make_pair(0, 0));

    while (!pq.empty()) {
        long long d = pq.top().first;
        int x = pq.top().second;
        pq.pop();

        if (d > dis[x]) continue;

        for (auto &edge : adj[x]) {
            int y = edge.first;
            int w = edge.second;

            long long new_dist = dis[x] + w;
            if (dis[y] > new_dist) {
                dis[y] = new_dist;
                pq.push(make_pair(dis[y], y));
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << dis[i] << " ";
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long n, m;
    cin >> n >> m;

    vector< vector< pair<int, int> > > adj(n);

    for (int i = 0; i < m; ++i) {
        long u, v, w;
        cin >> u >> v >> w;
        u--; v--; // 轉換成 0-based index
        adj[u].push_back(make_pair(v, w)); // 單向邊

    }

    dijkstra(n, adj);
}
