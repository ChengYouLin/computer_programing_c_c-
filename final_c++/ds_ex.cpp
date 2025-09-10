#include <iostream>  
#include <vector>    
#include <queue>     
#include <utility>  

using namespace std; 

const int INF = 1e9 + 10;


// 傳入的是節點數 n 和鄰接串列 adj
// adj[i] 儲存的是一個 vector，裡面每個元素是 pair<鄰接節點編號, 邊的權重>
// adj[1] = {{2, 5}, {3, 10}} ：
//  1->2 的邊權重是 5
//  1->3 的邊權重是 10
// adj[2] = {{1, 5}, {3, 2}} ：
//  2->1 的邊權重是 5
//  2->3 的邊權重是 2
void dijkstra(int n, vector< vector< pair<int, int> > > & adj) {

    // dis[i] 儲存從起點到節點 i 的最短距離
    // 初始化所有節點的距離為無限大
    
    // 這裡想要得到的是從起點到每個節點的最短距離
    // 假設總結點數是5
    // dis {1->1, 1->2, 1->3, 1->4, 1->5}
    // 要記得index已經減一，是從0開始的！
    vector<int> dis(n, INF);

    // 設定起點 (本程式預設為節點 0) 的距離為 0
    // 0->0 的距離是 0
    dis[0] = 0;

    // 建立一個優先佇列 (priority_queue)，作為小根堆 (min-heap) 使用
    // 儲存的內容是 pair<距離, 節點>
    // `greater<...>` 讓「距離」最小的元素會被排在最上面，優先被取出 FIFO
    priority_queue< pair<int, int>, vector< pair<int, int> >, greater< pair<int, int> > > pq;

    // 將起點放入優先佇列中，{距離為 0，節點編號為 0}
    pq.push(make_pair(0, 0));

    while (!pq.empty()) {

        // 從優先佇列頂端取出當前已知距離最小的節點
        pair<int, int> p = pq.top();
        pq.pop(); // 取出後就從佇列中移除

        int d = p.first;  // 這是到節點 x 的已知最短距離
        int x = p.second; // 這是節點的編號

        if (d > dis[x]) continue;


        for (size_t i = 0; i < adj[x].size(); ++i) {
            // y 是鄰居節點的編號，w 是從 x 到 y 這條邊的權重 (距離)
            // 也就是說，我們要找x->y的邊，看他的權重w
            
            int y = adj[x][i].first;
            int w = adj[x][i].second;


            // 如果今天在節點x = 0，
            // dis[0] = 0, dis[1] = INF, dis[2] = INF
            // 從adj得知，邊0->1的權重是5，邊0->2的權重是10
            // 我們只要看dis[0]的最短距離，加上現在得到的邊權重w，
            // 並回頭去看dis[y]的目前最短距離的值
            if (dis[y] > dis[x] + w) {
                // 如果dis[y]的目前最短距離大於dis[x] + w，
                // 也就是說我們找到了一條更短的路徑到達y
                // 更新到 y 的最短距離
                dis[y] = dis[x] + w;

                // 並將這個更新後的資訊 (新的較短距離, 節點 y) 推入優先佇列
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

        // 如果是無向圖，需要再加一條反向的邊：
        // adj[v].push_back(make_pair(u, w));
    }

    dijkstra(n, adj);

    return 0;
}