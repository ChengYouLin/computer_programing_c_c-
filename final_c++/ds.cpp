#include <iostream>  
#include <vector>    
#include <queue>     
#include <utility>  

using namespace std; 

const int INF = 1e9 + 10;

void dijkstra(int n, vector< vector< pair<int, int> > > & adj) {

    vector<int> dis(n, INF);

    dis[0] = 0;

    priority_queue< pair<int, int>, vector< pair<int, int> >, greater< pair<int, int> > > pq;

    pq.push(make_pair(0, 0));

    while (!pq.empty()) {
        pair<int, int> p = pq.top();
        pq.pop(); 

        int d = p.first;  
        int x = p.second; 

        if (d > dis[x]) continue;

        for (size_t i = 0; i < adj[x].size(); ++i) {
            int y = adj[x][i].first;
            int w = adj[x][i].second;

            if (dis[y] > dis[x] + w) {
                dis[y] = dis[x] + w;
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

    int n, m;
    cin >> n >> m;

    vector< vector< pair<int, int> > > adj(n);

    for (int i = 0; i < m; ++i) {
        int u, v, w; 
        cin >> u >> v >> w;

        u--; v--;

        adj[u].push_back(make_pair(v, w));

    }

    dijkstra(n, adj);

    return 0; 
}