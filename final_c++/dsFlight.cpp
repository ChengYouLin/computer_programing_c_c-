#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;


//4 5
//1 4 5
//1 2 4
//2 4 5
//1 3 2
//3 4 3

// 5 2 1 2


// 價格總和可能超過 int 的範圍 (約 2*10^9)，所以用 long long 比較保險
// INF 也跟著設成一個很大的 long long
const long long INF = 4e18; // 選擇一個足夠大的數字
// 題目要求的模數
const int MOD = 1e9 + 7;

// 我們將所有需要計算的資訊都作為參數傳入函式
// 使用 & (參考) 可以讓函式直接修改 main 函式中的變數，避免複製整個 vector
void dijkstra(int n, vector< vector< pair<int, int> > > & adj,
              vector<long long>& price, vector<int>& routes,
              vector<int>& min_flights, vector<int>& max_flights) {

    // --- 初始化起點狀態 ---
    // 這一步從 main 移到這裡，讓 dijkstra 函式更完整
    price[0] = 0;
    routes[0] = 1;
    min_flights[0] = 0; // 這兩項初始化為 0 也可以，因為起點的航班數就是 0
    max_flights[0] = 0;

    // 小根堆：pair<價格, 節點>
    // 價格要用 long long
    priority_queue< pair<long long, int>, vector< pair<long long, int> >, greater< pair<long long, int> > > pq;
    pq.push(make_pair(0, 0)); // 推入起點 {價格 0, 城市 0}

    while (!pq.empty()) {
        pair<long long, int> p = pq.top();
        pq.pop();

        long long d = p.first; // 當前路徑的價格
        int x = p.second;      // 當前城市 (節點)

        // 若這個節點已經有更低價格的路徑被處理過，略過
        if (d > price[x]) continue;

        // 遍歷所有從 x 出發的航班
        for (size_t i = 0; i < adj[x].size(); ++i) {
            int y = adj[x][i].first;  // 目的地城市
            int w = adj[x][i].second; // 航班價格

            // --- 這是本次修改的核心 ---

            // 情況一：找到了價格更低的路徑
            if (price[y] > price[x] + w) {
                // 更新價格
                price[y] = price[x] + w;
                // 因為是全新的最低價路徑，所以路徑數直接繼承自 x
                routes[y] = routes[x];
                // 航班數也是直接繼承並 +1
                min_flights[y] = min_flights[x] + 1;
                max_flights[y] = max_flights[x] + 1;
                // 將更新後的城市推入佇列，以便後續探索
                pq.push(make_pair(price[y], y));
            } 
            // 情況二：找到了價格一樣的路徑
            else if (price[y] == price[x] + w) {
                // 價格相同，路徑數要累加 (記得取模)
                routes[y] = (routes[y] + routes[x]) % MOD;
                // 更新最少航班數：在舊紀錄和新路徑中取較小值
                min_flights[y] = min(min_flights[y], min_flights[x] + 1);
                // 更新最多航班數：在舊紀錄和新路徑中取較大值
                max_flights[y] = max(max_flights[y], max_flights[x] + 1);
            }
        }
    }
    // 演算法結束後，所有 price, routes, min_flights, max_flights 陣列都已填寫完畢
    // 不再於此處打印，交由 main 函式處理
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
        u--; v--; // 轉換成 0-based index
        adj[u].push_back(make_pair(v, w));
    }

    // --- 建立儲存結果的陣列 ---
    vector<long long> price(n, INF);       // 儲存最低價格
    vector<int> routes(n, 0);              // 儲存路徑數
    vector<int> min_flights(n, INF);       // 儲存最少航班數 (初始設為無限大)
    vector<int> max_flights(n, 0);         // 儲存最多航班數 (初始設為 0)
    
    // 呼叫函式進行計算
    dijkstra(n, adj, price, routes, min_flights, max_flights);

    // --- 輸出最終結果 ---
    // 題目要求的是到城市 n 的結果，其索引為 n-1
    int destination_node = n - 1;
    cout << price[destination_node] << " " 
         << routes[destination_node] << " " 
         << min_flights[destination_node] << " " 
         << max_flights[destination_node] << '\n';
    
    return 0;
}