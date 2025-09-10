#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <vector>
#include <set>
#include <iterator>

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
        for (int i = 0; i < n; ++i) {
            cin >> d[i];
        }

        vector<long long> optimal_order;
        long long min_total_time = -1;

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
            int left = 0;
            int right = n - 1;
            while(left <= right) {
                if (left == right) {
                    optimal_order.push_back(sorted_d[left++]);
                } else {
                   optimal_order.push_back(sorted_d[left++]);
                   optimal_order.push_back(sorted_d[right--]);
                }
            }
             min_total_time = calculate_time(optimal_order, n, k, s);
        } else {
            multiset<long long> available_videos(d.begin(), d.end());
            optimal_order.reserve(n);

            long long current_sum = 0;
            int consecutive_count = 0;
            long long time_th = k;
            int consecutive_th = 3;

            while (!available_videos.empty()) {
                int n_remaining = available_videos.size();
                bool is_last_overall = (n_remaining == 1);
                long long video_to_add = -1;

                if (consecutive_count == 2) {
                    video_to_add = *available_videos.rbegin();
                } else {
                    long long required_max = time_th - current_sum;

                    if (required_max <= 0) {
                         video_to_add = *available_videos.begin();
                    } else {
                        auto it_upper = available_videos.lower_bound(required_max);

                        if (it_upper != available_videos.begin()) {
                            auto it_safe_max = prev(it_upper);
                            video_to_add = *it_safe_max;
                        } else {
                            video_to_add = *available_videos.begin();
                        }
                    }
                }

                optimal_order.push_back(video_to_add);

                auto it_to_erase = available_videos.find(video_to_add);
                 if (it_to_erase != available_videos.end()) {
                    available_videos.erase(it_to_erase);
                 } else {
                 }

                consecutive_count++;
                current_sum += video_to_add;

                bool play_ad = false;
                if (!is_last_overall) {
                    if (consecutive_count >= consecutive_th || current_sum >= time_th) {
                        play_ad = true;
                    }
                }

                if (play_ad) {
                    consecutive_count = 0;
                    current_sum = 0;
                }
            }
            min_total_time = calculate_time(optimal_order, n, k, s);
        }

        for (int i = 0; i < n; ++i) {
            cout << optimal_order[i] << (i == n - 1 ? "" : " ");
        }
        cout << "\n";
        cout << min_total_time << "\n";
    }
    return 0;
}