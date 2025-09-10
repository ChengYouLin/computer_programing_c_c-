#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

const long long INF = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int> > > adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        --u; --v;
        adj[u].push_back(make_pair(v, w));
    }

    vector<vector<long long> > dis(n, vector<long long>(2, INF));
    priority_queue< pair<long long, pair<int, int> >,
                    vector< pair<long long, pair<int, int> > >,
                    greater< pair<long long, pair<int, int> > > > pq;

    dis[0][0] = 0;
    pq.push(make_pair(0, make_pair(0, 0)));  // {距離, {節點, 是否使用折扣}}

    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second.first;
        int used = pq.top().second.second;
        pq.pop();

        if (d > dis[u][used]) continue;

        for (auto e : adj[u]) {
            int v = e.first;
            int w = e.second;

            // 不使用折扣
            if (dis[v][used] > d + w) {
                dis[v][used] = d + w;
                pq.push(make_pair(dis[v][used], make_pair(v, used)));
            }

            // 使用折扣（僅能用一次）
            if (used == 0 && dis[v][1] > d + w / 2) {
                dis[v][1] = d + w / 2;
                pq.push(make_pair(dis[v][1], make_pair(v, 1)));
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << " ";
        cout << min(dis[i][0], dis[i][1]);
    }
    cout << '\n';

    return 0;
}
