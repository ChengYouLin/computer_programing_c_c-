#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <set>
#include <cmath>

using namespace std;

long long calculate_time(const vector<long long>& order, int n, long long k, const string& account_type) {
    if (n == 0) return 0;

    long long total_time = 0;
    long long consecutive_videos = 0;
    long long accumulated_time = 0;
    long long ad_dur = 0;
    long long consecutive_th = 0;
    long long time_th = 0;

    if (account_type == "Premium") {
        ad_dur = 1;
        consecutive_th = 3;
        time_th = k;
    } else if (account_type == "Basic") {
        ad_dur = 2;
        consecutive_th = 2;
        time_th = k / 2;
    } else {
        ad_dur = 3;
        consecutive_th = 1;
        time_th = k / 3;
    }

    for (int i = 0; i < n; ++i) {
        long long current_video_duration = order[i];
        total_time += current_video_duration;
        consecutive_videos++;
        accumulated_time += current_video_duration;

        bool play_ad = false;
        if (i < n - 1) {
            if (consecutive_videos >= consecutive_th || accumulated_time >= time_th) {
                play_ad = true;
            }
        }

        if (play_ad) {
            total_time += ad_dur;
            consecutive_videos = 0;
            accumulated_time = 0;
        }
    }
    return total_time;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        string s;
        int n;
        long long k;
        cin >> s >> n >> k;
        vector<long long> d(n);
        for (int i = 0; i < n; ++i) cin >> d[i];

        vector<long long> optimal_order;
        long long min_total_time = 0;

        if (n == 0) {
            optimal_order.clear();
            min_total_time = 0;
        } else if (s == "Trial") {
            optimal_order = d;
            sort(optimal_order.begin(), optimal_order.end());
            min_total_time = calculate_time(optimal_order, n, k, s);

        } else if (s == "Basic") {
            vector<long long> sorted_d = d;
            sort(sorted_d.begin(), sorted_d.end());
            optimal_order.reserve(n);
            int left = 0, right = n - 1;
            while (left <= right) {
                if (left == right) {
                    optimal_order.push_back(sorted_d[left++]);
                } else {
                    optimal_order.push_back(sorted_d[left++]);
                    optimal_order.push_back(sorted_d[right--]);
                }
            }
            min_total_time = calculate_time(optimal_order, n, k, s);

        } else { // Premium
            multiset<long long> pool(d.begin(), d.end());
            optimal_order.reserve(n);

            // x + y < k 
            while (pool.size() >= 3) {
                auto it_x = pool.begin();
                long long x = *it_x;
                pool.erase(it_x);

                long long max_y = k - x;
                auto it_y = pool.lower_bound(max_y);
                if (it_y == pool.begin()) {
                    pool.insert(x);
                    break;
                }
                --it_y; // best fit < k - x
                long long y = *it_y;
                pool.erase(it_y);

                auto it_z = prev(pool.end());
                long long z = *it_z;
                pool.erase(it_z);

                if (x + y < k) {
                    optimal_order.push_back(x);
                    optimal_order.push_back(y);
                    optimal_order.push_back(z);
                } else {
                    pool.insert(x);
                    pool.insert(y);
                    pool.insert(z);
                    break;
                }
            }

            // x + y >= k
            while (pool.size() >= 2) {
                auto it_x = pool.begin();
                auto it_y = prev(pool.end());
                long long x = *it_x;
                long long y = *it_y;
                if (x + y >= k) {
                    pool.erase(it_x);
                    it_y = pool.find(y); 
                    pool.erase(it_y);
                    optimal_order.push_back(x);
                    optimal_order.push_back(y);
                } else {
                    break;
                }
            }

            // each >= k
            while (!pool.empty()) {
                auto it = prev(pool.end());
                optimal_order.push_back(*it);
                pool.erase(it);
            }

            min_total_time = calculate_time(optimal_order, n, k, s);
        }

        for (int i = 0; i < n; ++i) {
            cout << optimal_order[i] << (i == n - 1 ? "" : " ");
        }
        cout << "\n" << min_total_time << "\n";
    }
    return 0;
}