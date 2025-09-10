#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>

using namespace std;

const long long INF = 4000000000000000000LL; 

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector< vector< pair<int, int> > > adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;ㄅ
        adj[u].push_back(make_pair(v, w));
    }

    // dis[i][0] = 未使用優惠券
    // dis[i][1] = 已使用優惠券
    vector< vector<long long> > dis(n, vector<long long>(2, INF));

    //pair<價格, pair<城市, 是否使用優惠券> > 
    typedef pair<long long, pair<int, int> > State;

    priority_queue<State, vector<State>, greater<State> > pq;
    dis[0][0] = 0;

    // 初始狀態，從城市 0 開始，未使用優惠券 
    // < 0 還在原點沒有花錢 <0 城市編號, 0 沒有使用過優惠券> >
    pq.push(make_pair(0LL, make_pair(0, 0)));

    while (!pq.empty()) {
        State curr = pq.top(); pq.pop();
        long long d = curr.first; // 當前的花費
        int x = curr.second.first; // 當前的城市編號
        int coupon_used = curr.second.second; // 是否使用過優惠券

        // 如果當前的花費已經大於已知的最小花費，則跳過
        // 且 是否使用過優惠券要相同的情況下
        if (d > dis[x][coupon_used]) continue; 

        for (size_t i = 0; i < adj[x].size(); ++i) {
            // 遍歷當前城市 x 的所有鄰接城市
            int y = adj[x][i].first; // 鄰接城市編號
            int w = adj[x][i].second; // 從 x -> y 的花費


            // 分成使用過優惠券和未使用優惠券兩種情況
            if (coupon_used == 0) {

                // 未使用優惠券的情況
                // 如果未使用優惠券，則可以選擇使用或不使用，兩種結果，都放入優先隊列queue
            
                // 先不使用優惠券的情況
                // 原本到該點的花費 >  當前花費+原始價格
                if (dis[y][0] > d + w) {
                    dis[y][0] = d + w;
                    pq.push(make_pair(dis[y][0], make_pair(y, 0)));
                }

                // 使用優惠券的情況
                // 原本到該點的花費 > 當前花費+ 優惠券價格 = 當前花費 + w / 2
                if (dis[y][1] > d + (w / 2)) {
                    dis[y][1] = d + (w / 2);
                    pq.push(make_pair(dis[y][1], make_pair(y, 1)));
                }

                // 如果已經使用過優惠券的情況
            } else {

                // 已使用優惠券的情況，只需要考慮原始價格
                // 原本到該點的花費 > 當前花費 + 原始價格

                if (dis[y][1] > d + w) {
                    dis[y][1] = d + w;
                    pq.push(make_pair(dis[y][1], make_pair(y, 1)));
                }
            }
        }
    }

    //for (int i = 0; i < n-1; ++i) {
    //    cout << min(dis[i][0], dis[i][1]) << " ";
    //}

    cout << min(dis[n - 1][0], dis[n - 1][1]) << '\n';

    return 0;
}
