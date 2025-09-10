#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>


//5 6 2
//1 2 8
//1 3 4
//2 4 5
//3 4 1
//4 5 6
//1 5 100

// 6

using namespace std;

const long long INF = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m, K;
    cin >> n >> m >> K;  // K = 可使用優惠券次數

    vector< vector< pair<int, int> > > adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        adj[u].push_back(make_pair(v, w));
    }

    vector< vector< long long > > dis(n, vector< long long >(K + 1, INF));
    dis[0][0] = 0;

    typedef pair< long long, pair< int, int > > State;
    priority_queue< State, vector< State >, greater< State > > pq;
    pq.push(make_pair(0LL, make_pair(0, 0)));  // {cost, {city, used_coupon_count}}

    while (!pq.empty()) {
        State curr = pq.top(); pq.pop();
        long long d = curr.first;
        int x = curr.second.first;
        int used = curr.second.second;

        if (d > dis[x][used]) continue;

        for (size_t i = 0; i < adj[x].size(); ++i) {
            int y = adj[x][i].first;
            int w = adj[x][i].second;

            // 不使用優惠券
            if (dis[y][used] > d + w) {
                dis[y][used] = d + w;
                pq.push(make_pair(dis[y][used], make_pair(y, used)));
            }

            // 使用優惠券（限 K 次）
            if (used < K) {
                long long coupon_cost = d + w / 2;
                if (dis[y][used + 1] > coupon_cost) {
                    dis[y][used + 1] = coupon_cost;
                    pq.push(make_pair(dis[y][used + 1], make_pair(y, used + 1)));
                }
            }
        }
    }

    long long ans = INF;
    for (int k = 0; k <= K; ++k) {
        ans = min(ans, dis[n - 1][k]);
    }

    cout << ans << '\n';
    return 0;
}
