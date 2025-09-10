#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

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


        std::vector<long long> sorted_d = d;
        std::sort(sorted_d.begin(), sorted_d.end());

        long long threshold = -1; 
        int consecutive_limit = 0; 
        int ad_duration = 0;     

        if (s == "Premium") {
            threshold = k;
            consecutive_limit = 3;
            ad_duration = 1;
        } else if (s == "Basic") {
            threshold = (k >= 2) ? (k / 2) : 0;
            consecutive_limit = 2; 
            ad_duration = 2;
        } else { 
            threshold = (k >= 3) ? (k / 3) : 0;
            consecutive_limit = 1; 
            ad_duration = 3;
        }
        if (consecutive_limit <= 0) consecutive_limit = 1;

        std::vector<long long> optimal_order;
        optimal_order.reserve(n); 

        int C = consecutive_limit;
        int num_rows = (n + C - 1) / C;

        for (int i = 0; i < num_rows; ++i) { 
            for (int j = 0; j < C; ++j) {

                int idx = i + j * num_rows;
                if (idx < n) {
                    optimal_order.push_back(sorted_d[idx]);
                }
            }
        }


        long long total_time = 0;             
        long long current_cumulative_time = 0;
        int current_consecutive_count = 0;  

        for (int i = 0; i < n; ++i) {
            total_time += optimal_order[i];
            current_cumulative_time += optimal_order[i];
            current_consecutive_count++;

            if (i < n - 1) {
                bool ad_triggered = false;

                bool condition_C = (consecutive_limit > 0 && current_consecutive_count >= consecutive_limit);

                bool condition_T = (threshold >= 0 && current_cumulative_time >= threshold);

                if (condition_C || condition_T) {
                   ad_triggered = true;
                }

                if (ad_triggered) {
                    total_time += ad_duration; 
                    current_cumulative_time = 0;
                    current_consecutive_count = 0;
                }
            }
        }


        for (int i = 0; i < n; ++i) {
            std::cout << optimal_order[i] << (i == n - 1 ? "" : " ");
        }
        std::cout << "\n";
        std::cout << total_time << "\n";
    }
    return 0;
}