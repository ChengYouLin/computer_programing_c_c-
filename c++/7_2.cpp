#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        string userType;
        int n;
        ll k;
        cin >> userType >> n >> k;

        vector<int> videos(n);
        for (int i = 0; i < n; ++i) {
            cin >> videos[i];
        }

        if (userType == "Trial") {
            sort(videos.begin(), videos.end()); // 小的影片排前面
        } else {
            sort(videos.rbegin(), videos.rend()); // 長的影片排前面
        }

        vector<int> output = videos;

        ll total_time = 0;
        ll ad_time = 0;
        ll acc_time = 0; // 累積時間
        int consecutive = 0; // 連續觀看影片數

        int limit_consecutive, ad_length;
        ll limit_time;

        if (userType == "Premium") {
            limit_consecutive = 3;
            ad_length = 1;
            limit_time = k;
        } else if (userType == "Basic") {
            limit_consecutive = 2;
            ad_length = 2;
            limit_time = k / 2;
        } else { // Trial
            limit_consecutive = 1;
            ad_length = 3;
            limit_time = k / 3;
        }

        for (int i = 0; i < n; ++i) {
            total_time += videos[i];
            acc_time += videos[i];
            consecutive++;

            bool need_ad = false;

            if (userType == "Trial") {
                if (i != n - 1) { // 最後一個影片後不放廣告
                    need_ad = true;
                }
            } else {
                if (consecutive >= limit_consecutive || acc_time >= limit_time) {
                    if (i != n - 1) { // 最後一個影片後不放廣告
                        need_ad = true;
                    }
                }
            }

            if (need_ad) {
                total_time += ad_length;
                acc_time = 0;
                consecutive = 0;
            }
        }

        // 輸出順序
        for (int i = 0; i < n; ++i) {
            cout << output[i];
            if (i != n-1) cout << ' ';
        }
        cout << '\n';

        // 輸出最小總時間
        cout << total_time << '\n';
    }
}
