#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

long long calculate_time(const std::vector<long long>& order, int n, long long k, const std::string& account_type) {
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
            if (account_type == "Premium") {
                if (consecutive_videos >= consecutive_th || accumulated_time >= time_th) {
                    play_ad = true;
                }
            } else if (account_type == "Basic") {
                if (consecutive_videos >= consecutive_th || accumulated_time >= time_th) {
                    play_ad = true;
                }
            } else {
                if (consecutive_videos >= consecutive_th || accumulated_time >= time_th) {
                    play_ad = true;
                }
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
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    while (t--) {
        std::string s;
        int n;
        long long k;
        std::cin >> s >> n >> k;
        std::vector<long long> d(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> d[i];
        }

        std::vector<long long> optimal_order;
        long long min_total_time = 0;

        if (n == 0) {
             min_total_time = 0;
        }
        else if (s == "Trial") {
            optimal_order = d;
            std::sort(optimal_order.begin(), optimal_order.end());
            min_total_time = calculate_time(optimal_order, n, k, s);
        }
        else if (s == "Basic") {
            long long time_th = k / 2;
            std::vector<long long> small_videos;
            std::vector<long long> large_videos;
            small_videos.reserve(n);
            large_videos.reserve(n);
            for (long long duration : d) {
                if (duration >= time_th) {
                    large_videos.push_back(duration);
                } else {
                    small_videos.push_back(duration);
                }
            }
             std::sort(small_videos.begin(), small_videos.end());
             std::sort(large_videos.begin(), large_videos.end());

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
        }
        else {
            std::vector<long long> sorted_d = d;
            std::sort(sorted_d.begin(), sorted_d.end());

            optimal_order.reserve(n);
            int left = 0;
            int right = n - 1;

            while (left < right) {
                 if (left + 1 == right) {
                    optimal_order.push_back(sorted_d[left]);
                    optimal_order.push_back(sorted_d[right]);
                    left++;
                    right--;
                 } else if (left + 2 <= right) {
                     if (sorted_d[left] + sorted_d[left + 1] < k) {
                         optimal_order.push_back(sorted_d[left]);
                         optimal_order.push_back(sorted_d[left + 1]);
                         optimal_order.push_back(sorted_d[right]);
                         left += 2;
                         right -= 1;
                     } else {
                         optimal_order.push_back(sorted_d[left]);
                         optimal_order.push_back(sorted_d[right]);
                         left += 1;
                         right -= 1;
                     }
                 } else {
                      break;
                 }
             }
             if (left == right) {
                 optimal_order.push_back(sorted_d[left]);
             }
            min_total_time = calculate_time(optimal_order, n, k, s);
        }

        for (int i = 0; i < n; ++i) {
            std::cout << optimal_order[i] << (i == n - 1 ? "" : " ");
        }
        std::cout << "\n";
        std::cout << min_total_time << "\n";
    }
    return 0;
}