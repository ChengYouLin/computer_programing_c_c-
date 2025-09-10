#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>

using namespace std;

const long long INF = 4000000000000000000LL;

int n, m;
vector< vector< pair<int, int> > > adj;
vector< vector< long long > > dis;
vector< vector< vector< int > > > parents;

// 用來儲存所有最短路徑
vector< vector< int > > all_paths;

void backtrack(int node, int state, vector< int > & path) {
    path.push_back(node);
    if (node == 0) {
        vector< int > temp = path;
        reverse(temp.begin(), temp.end());
        all_paths.push_back(temp);
    } else {
        for (size_t i = 0; i < parents[node][state].size(); ++i) {
            int prev = parents[node][state][i];
            backtrack(prev, state, path);
        }
    }
    path.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    adj.assign(n, vector< pair<int, int> >());
    dis.assign(n, vector< long long >(2, INF));
    parents.assign(n, vector< vector< int > >(2));

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        adj[u].push_back(make_pair(v, w));
    }

    typedef pair< long long, pair< int, int > > State;
    priority_queue< State, vector< State >, greater< State > > pq;
    dis[0][0] = 0;
    pq.push(make_pair(0LL, make_pair(0, 0)));

    while (!pq.empty()) {
        State curr = pq.top(); pq.pop();
        long long d = curr.first;
        int x = curr.second.first;
        int coupon_used = curr.second.second;

        if (d > dis[x][coupon_used]) continue;

        for (size_t i = 0; i < adj[x].size(); ++i) {
            int y = adj[x][i].first;
            int w = adj[x][i].second;

            if (coupon_used == 0) {
                long long normal_cost = d + w;
                long long coupon_cost = d + w / 2;

                if (dis[y][0] > normal_cost) {
                    dis[y][0] = normal_cost;
                    pq.push(make_pair(dis[y][0], make_pair(y, 0)));
                    parents[y][0].clear();
                    parents[y][0].push_back(x);
                } else if (dis[y][0] == normal_cost) {
                    parents[y][0].push_back(x);
                }

                if (dis[y][1] > coupon_cost) {
                    dis[y][1] = coupon_cost;
                    pq.push(make_pair(dis[y][1], make_pair(y, 1)));
                    parents[y][1].clear();
                    parents[y][1].push_back(x);
                } else if (dis[y][1] == coupon_cost) {
                    parents[y][1].push_back(x);
                }
            } else {
                long long cost = d + w;
                if (dis[y][1] > cost) {
                    dis[y][1] = cost;
                    pq.push(make_pair(dis[y][1], make_pair(y, 1)));
                    parents[y][1].clear();
                    parents[y][1].push_back(x);
                } else if (dis[y][1] == cost) {
                    parents[y][1].push_back(x);
                }
            }
        }
    }

    long long shortest = dis[n - 1][0];
    int final_state = 0;
    if (dis[n - 1][1] < shortest) {
        shortest = dis[n - 1][1];
        final_state = 1;
    }

    cout << shortest << '\n';

    vector< int > path;
    backtrack(n - 1, final_state, path);

    for (size_t i = 0; i < all_paths.size(); ++i) {
        for (size_t j = 0; j < all_paths[i].size(); ++j) {
            cout << all_paths[i][j] + 1 << " ";
        }
        cout << "\n";
    }

    return 0;
}