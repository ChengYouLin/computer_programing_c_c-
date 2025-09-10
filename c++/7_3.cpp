#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm> 

long long calculate_total_time(int ad_duration, int consecutive_threshold, int time_threshold, const std::vector<int>& videos) {
    long long total_time = 0;
    int consecutive_no_ad_videos = 0;
    long long time_since_last_ad = 0;
    int n = videos.size();

    if (n == 0) return 0; 

    for (int i = 0; i < n; ++i) {
        long long current_video_duration = videos[i];
        total_time += current_video_duration;

        bool play_ad = false;
        if (consecutive_no_ad_videos + 1 >= consecutive_threshold) {
            play_ad = true;
        }
        if (time_since_last_ad + current_video_duration >= time_threshold) {
            play_ad = true;
        }

        if (play_ad && i < n - 1) { 
            total_time += ad_duration;
            consecutive_no_ad_videos = 0;
            time_since_last_ad = 0;
        } else if (!play_ad) { 
            consecutive_no_ad_videos++;
            time_since_last_ad += current_video_duration;
        } else {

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
        std::string user_level_str;
        int n;
        long long k_ignored; 
        std::cin >> user_level_str >> n >> k_ignored;

        std::vector<int> d(n); 
        for (int i = 0; i < n; ++i) {
            std::cin >> d[i];
        }

        int ad_duration = 0;
        int consecutive_threshold = 0;
        int time_threshold = 0;

        if (user_level_str == "Premium") {
            ad_duration = 1;
            consecutive_threshold = 3;
            time_threshold = 60;
        } else if (user_level_str == "Basic") {
            ad_duration = 2;
            consecutive_threshold = 2;
            time_threshold = 90;
        } else { 
            ad_duration = 3;
            consecutive_threshold = 1;
            time_threshold = 120;
        }

        std::vector<int> sorted_d = d; 
        if (n > 0) {
           std::sort(sorted_d.begin(), sorted_d.end());
        }


        long long min_total_time = calculate_total_time(ad_duration, consecutive_threshold, time_threshold, sorted_d);

        for (int i = 0; i < n; ++i) {
            std::cout << sorted_d[i] << (i == n - 1 ? "" : " ");
        }
        std::cout << "\n";

        std::cout << min_total_time << "\n";
    }

    return 0;
}