#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--){
        int n;
        long long k;
        cin >> n >> k;
        
        vector<long long> dp(k + 1, 0);

        for(int i = 0; i < n; i++){
            long long s, h, c;
            cin >> s >> h >> c;
            
            
            if(c == -1){
                // S 是指當前的容量
                // s 是指當前的物品大小
                for(long long S = s; S <= k; S++){
                    // 因為可以重複，所以順序從左到右，右邊的狀態可以用前面更新的結果
                    dp[S] = max(dp[S], dp[S - s] + h);
                }
            }else{
                // c 是指當前的物品數量
                // s 是指當前的物品大小
                // b 是指當前的物品大小的倍數(1,2,4,8...)
                // 透過min 來找到c 拆解成二進位後的最後剩下的 

                for(long long b = 1; c > 0; b <<= 1){
                    long long take = min(b,c);
                    long long total_s = take * s;
                    long long total_h = take * h;
                    for(long long S = k; S >= total_s; S--){
                        dp[S] = max(dp[S], dp[S - total_s] + total_h);
                    }
                    c -= take;
                }
            }

        }
        // 輸出最大 happiness
        cout << *max_element(dp.begin(), dp.end()) << '\n';
    }
}