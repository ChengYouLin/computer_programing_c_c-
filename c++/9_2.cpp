#include <iostream>
#include <vector>
#include <algorithm>
#include <deque> // Required for deque

using namespace std;

const int MOD = 1e9 + 7;

struct ChocolateBox {
    int cost;
    int happiness;
};

struct CoffeeMachine {
    int purchase_cost; // a_i
    int cup_cost;      // b_i
    int cup_happiness; // c_i
};

struct DpState {
    long long happiness;
    int ways;

    DpState() : happiness(-1), ways(0) {}
};

// Helper for deque elements
struct DequeNode {
    long long metric_value; // dp[y].happiness - (y/b)*c_val
    int original_budget_y;  // y
    int ways_from_y;
};


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n_choc, m_coffee;
    long long C_budget;
    cin >> n_choc >> m_coffee >> C_budget;

    vector<ChocolateBox> chocolates(n_choc);
    for (int i = 0; i < n_choc; ++i) {
        cin >> chocolates[i].cost >> chocolates[i].happiness;
    }

    vector<CoffeeMachine> coffee_machines(m_coffee);
    for (int i = 0; i < m_coffee; ++i) {
        cin >> coffee_machines[i].purchase_cost >> coffee_machines[i].cup_cost >> coffee_machines[i].cup_happiness;
    }

    vector<DpState> dp(C_budget + 1);
    dp[0].happiness = 0;
    dp[0].ways = 1;

    // Process Chocolate Boxes (0/1 Knapsack)
    for (const auto& box : chocolates) {
        for (long long cost = C_budget; cost >= box.cost; --cost) {
            if (dp[cost - box.cost].happiness != -1) {
                long long new_happiness = dp[cost - box.cost].happiness + box.happiness;
                int ways_from_prev = dp[cost - box.cost].ways;

                if (new_happiness > dp[cost].happiness) {
                    dp[cost].happiness = new_happiness;
                    dp[cost].ways = ways_from_prev;
                } else if (new_happiness == dp[cost].happiness && new_happiness != -1) {
                    dp[cost].ways = (dp[cost].ways + ways_from_prev) % MOD;
                }
            }
        }
    }

    // Process Coffee Machines (Multiple Choice Knapsack with Arithmetic Progression Items - Deque Optimized)
    // dp_current stores the DP state before considering the current machine.
    // dp_next_machine will store the DP state after considering the current machine.
    vector<DpState> dp_next_machine(C_budget + 1);

    for (const auto& machine : coffee_machines) {
        // Initialize dp_next_machine with current dp (option: don't use this machine)
        for(long long c = 0; c <= C_budget; ++c) {
            dp_next_machine[c] = dp[c];
        }

        int purchase_a = machine.purchase_cost;
        int cup_b = machine.cup_cost;
        int cup_c_val = machine.cup_happiness;

        if (cup_b == 0) { // Should not happen based on constraints (b_i >= 1), but good for robustness
            // If cup_cost is 0, can brew infinite cups for 0 cost if cup_happiness > 0.
            // This case needs special handling if cup_happiness > 0.
            // Given b_i >= 1, this branch is mostly defensive.
            // If cup_happiness is also 0, it's just like a chocolate box (purchase_a, 0).
            // For now, assume b_i >= 1 as per constraints.
            // If we were to handle b_i=0, c_i > 0: if affordable, happiness -> infinity.
            // If b_i=0, c_i = 0: item (purchase_a, 0)
             for (long long cost = C_budget; cost >= purchase_a; --cost) {
                if (dp[cost - purchase_a].happiness != -1) { // 0 happiness from this machine
                    long long new_happiness = dp[cost - purchase_a].happiness; // +0
                    int ways_from_prev = dp[cost - purchase_a].ways;
                    if (new_happiness > dp_next_machine[cost].happiness) {
                        dp_next_machine[cost].happiness = new_happiness;
                        dp_next_machine[cost].ways = ways_from_prev;
                    } else if (new_happiness == dp_next_machine[cost].happiness && new_happiness != -1) {
                        dp_next_machine[cost].ways = (dp_next_machine[cost].ways + ways_from_prev) % MOD;
                    }
                }
            }
            dp = dp_next_machine; // Update main dp table
            continue; 
        }


        // For each remainder r when budget_for_cups_and_prev_items is divided by cup_b
        for (int r = 0; r < cup_b; ++r) {
            deque<DequeNode> dq;
            // Iterate through total_budget such that (total_budget - purchase_a) % cup_b == r
            // total_budget = purchase_a + k*cup_b + r
            for (long long j = r; purchase_a + j <= C_budget; j += cup_b) {
                // j is the budget used for cups and previous items (excluding purchase_a)
                // Only consider if dp[j].happiness != -1 (reachable state)
                if (dp[j].happiness != -1) {
                    long long metric = dp[j].happiness - (j / cup_b) * cup_c_val;
                    // Maintain deque in decreasing order of metric
                    while (!dq.empty() && dq.back().metric_value <= metric) {
                        dq.pop_back();
                    }
                    dq.push_back(DequeNode{metric, (int)j, dp[j].ways});
                }
                // Remove elements from deque that are out of range (cannot use more than available budget)
                while (!dq.empty() && purchase_a + dq.front().original_budget_y < purchase_a + j - (C_budget - purchase_a)) {
                    dq.pop_front();
                }
                if (!dq.empty()) {
                    long long max_metric_at_front = dq.front().metric_value; // Metric of the best option(s)
                    long long achieved_happiness_val = max_metric_at_front 
                                                    + (j / cup_b) * cup_c_val;
                    
                    int summed_ways_for_this_happiness = 0;
                    // Iterate through elements in deque that share the same optimal metric
                    for (size_t k_dq = 0; k_dq < dq.size(); ++k_dq) {
                        if (dq[k_dq].metric_value == max_metric_at_front) {
                            summed_ways_for_this_happiness = (summed_ways_for_this_happiness + dq[k_dq].ways_from_y) % MOD;
                        } else {
                            // Since deque's metric_value is non-increasing from front, we can break
                            break; 
                        }
                    }
                    
                    long long target_total_budget = purchase_a + j;

                    if (achieved_happiness_val > dp_next_machine[target_total_budget].happiness) {
                        dp_next_machine[target_total_budget].happiness = achieved_happiness_val;
                        dp_next_machine[target_total_budget].ways = summed_ways_for_this_happiness;
                    } else if (achieved_happiness_val == dp_next_machine[target_total_budget].happiness && achieved_happiness_val != -1) {
                        dp_next_machine[target_total_budget].ways = (dp_next_machine[target_total_budget].ways + summed_ways_for_this_happiness) % MOD;
                    }
                }
            }
        }
        dp = dp_next_machine; // Update main dp table for the next machine
    }


    long long max_overall_happiness = 0;
    for (long long cost = 0; cost <= C_budget; ++cost) {
        if (dp[cost].happiness > max_overall_happiness) {
            max_overall_happiness = dp[cost].happiness;
        }
    }
    
    // Handling for max_overall_happiness == 0 (Sample 4 logic)
    if (max_overall_happiness == 0) {
        bool can_achieve_positive_happiness = false;
        for (long long cost = 0; cost <= C_budget; ++cost) {
            if (dp[cost].happiness > 0) {
                can_achieve_positive_happiness = true;
                break;
            }
        }

        if (!can_achieve_positive_happiness) { // Truly no positive happiness is possible
            // Count ways to spend <= C_budget using only machine purchase costs (0 happiness from cups)
            vector<int> dp_zero_ways(C_budget + 1, 0);
            dp_zero_ways[0] = 1; // Way of buying nothing

            for (const auto& machine : coffee_machines) {
                 // Each machine purchase (cost machine.purchase_cost, happiness 0) is a 0/1 item
                for (long long cost_val = C_budget; cost_val >= machine.purchase_cost; --cost_val) {
                    dp_zero_ways[cost_val] = (dp_zero_ways[cost_val] + dp_zero_ways[cost_val - machine.purchase_cost]) % MOD;
                }
            }
            
            long long total_zero_happiness_ways = 0;
            for (long long cost_val = 0; cost_val <= C_budget; ++cost_val) {
                 total_zero_happiness_ways = (total_zero_happiness_ways + dp_zero_ways[cost_val]) % MOD;
            }
             if (total_zero_happiness_ways == 0 && C_budget >=0) { // Should at least have 1 way (buy nothing)
                total_zero_happiness_ways = 1;
             }


            cout << 0 << " " << total_zero_happiness_ways << endl;

        } else { // Positive happiness was possible, but max happened to be 0 (e.g. all items have 0 happiness, though constraints y_i,c_i >=1)
                 // This case implies the main DP correctly found max_overall_happiness = 0.
            long long final_ways = 0;
            for (long long cost = 0; cost <= C_budget; ++cost) {
                if (dp[cost].happiness == 0) { // Max is 0, sum ways for 0.
                    final_ways = (final_ways + dp[cost].ways) % MOD;
                }
            }
            if (final_ways == 0 && max_overall_happiness == 0) final_ways = 1; 
            cout << 0 << " " << final_ways << endl;
        }

    } else { // max_overall_happiness > 0
        long long final_ways = 0;
        for (long long cost = 0; cost <= C_budget; ++cost) {
            if (dp[cost].happiness == max_overall_happiness) {
                final_ways = (final_ways + dp[cost].ways) % MOD;
            }
        }
        cout << max_overall_happiness << " " << final_ways << endl;
    }

    return 0;
}
