#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>
using namespace std;
#define i28 __int128
using u128 = unsigned __int128;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
using ll = long long;
template<class T> int topbit(T t){return t==0?-1:63-__builtin_clzll(t);}
template<class T> int botbit(T t){return t==0?64:__builtin_ctzll(t);}
template<class T> int popcount(T t){return __builtin_popcountll(t);}
#define si(x) (int)x.size()
const int inf = 1e9;
void dijkstra(int n, vector<vector<pair<int, int> > >& adj) {
    // 0 -> n - 1 
    vector<int> dis(n, inf), vis(n);
    priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int>>> pq;
    dis[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, x] = pq.top();
        pq.pop();

        if (vis[x]) {
            continue;
        }
        vis[x] = 1;

        for (auto [y, w] : adj[x]) {
            if (vis[y]) {
                continue;
            }
            if (dis[y] > dis[x] + w) {
                dis[y] = dis[x] + w;
                pq.push({dis[y], y});
            }
        }
    }

    cout << dis[n - 1] << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;    
    
    vector<vector<pair<int, int>>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dijkstra(n, adj);
}