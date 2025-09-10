#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <vector>

using namespace std;

long long calculate_time(const vector<long long>& order, int n, long long k, const string& account_type) {
    if (n == 0) {
        return 0;
    }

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
            if ((consecutive_th > 0 && consecutive_videos >= consecutive_th) || (time_th > 0 && accumulated_time >= time_th)) {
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
        long long total_video_duration = 0;
        for (int i = 0; i < n; ++i) {
            cin >> d[i];
            total_video_duration += d[i];
        }

        vector<long long> optimal_order;
        long long min_total_time = -1;

        if (n == 0) {
             min_total_time = 0;
             optimal_order.clear();
        } else if (s == "Trial") {
            optimal_order = d;
            sort(optimal_order.begin(), optimal_order.end());
            min_total_time = total_video_duration + (long long)(n - 1) * 3LL;
        } else if (s == "Basic") {
            long long time_th = k / 2;
            vector<long long> small_videos;
            vector<long long> large_videos;
            small_videos.reserve(n);
            large_videos.reserve(n);

            for (long long duration : d) {
                if (time_th <= 0 || duration >= time_th) {
                    large_videos.push_back(duration);
                } else {
                    small_videos.push_back(duration);
                }
            }
             sort(small_videos.begin(), small_videos.end());
             sort(large_videos.begin(), large_videos.end());

            optimal_order.reserve(n);
            size_t s_ptr = 0, l_ptr = 0;
            while (s_ptr < small_videos.size() && l_ptr < large_videos.size()) {
                optimal_order.push_back(small_videos[s_ptr++]);
                optimal_order.push_back(large_videos[l_ptr++]);
            }
            while (s_ptr < small_videos.size()) {
                optimal_order.push_back(small_videos[s_ptr++]);
            }
            while (l_ptr < large_videos.size()) {
                optimal_order.push_back(large_videos[l_ptr++]);
            }
            min_total_time = calculate_time(optimal_order, n, k, s);
        } else {
            vector<long long> sorted_d1 = d;
            sort(sorted_d1.begin(), sorted_d1.end());
            vector<long long> order1;
            order1.reserve(n);
            int left1 = 0;
            int right1 = n - 1;
            while (left1 + 2 <= right1) {
                 order1.push_back(sorted_d1[left1]);
                 order1.push_back(sorted_d1[left1 + 1]);
                 order1.push_back(sorted_d1[right1]);
                 left1 += 2;
                 right1 -= 1;
             }
             while (left1 <= right1) {
                 order1.push_back(sorted_d1[left1++]);
             }
            long long time1 = calculate_time(order1, n, k, s);

            vector<long long> order2 = d;
            sort(order2.begin(), order2.end());
            long long time2 = calculate_time(order2, n, k, s);

            if (time1 <= time2) {
                min_total_time = time1;
                optimal_order = order1;
            } else {
                min_total_time = time2;
                optimal_order = order2;
            }
        }

        for (int i = 0; i < n; ++i) {
             if (i < optimal_order.size()) {
                 cout << optimal_order[i] << (i == n - 1 ? "" : " ");
             }
        }
        cout << "\n";
        cout << min_total_time << "\n";
    }
    return 0;
}