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
    int original_budget_y;  // y (this is the 'j' in dp[j] that forms the base)
    int ways_from_y;      // dp[y].ways
    
    DequeNode(long long val, int budget, int ways) : metric_value(val), original_budget_y(budget), ways_from_y(ways) {}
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
                } else if (new_happiness == dp[cost].happiness && new_happiness != -1) { // Check new_happiness != -1 to avoid issues if dp[cost].happiness was also -1
                    dp[cost].ways = (dp[cost].ways + ways_from_prev) % MOD;
                }
            }
        }
    }
    
    vector<DpState> dp_next_machine(C_budget + 1);

    for (const auto& machine : coffee_machines) {
        for(long long c = 0; c <= C_budget; ++c) {
            dp_next_machine[c] = dp[c]; // Initialize with option of not using this machine
        }

        int purchase_a = machine.purchase_cost;
        int cup_b = machine.cup_cost;
        int cup_c_val = machine.cup_happiness;

        // Constraints: b_i >= 1, c_i >= 1.

        for (int r = 0; r < cup_b; ++r) { // Iterate over remainders for cup_b
            deque<DequeNode> dq;
            // current_j_for_cups_and_prev_items = k_prime * cup_b + r
            // This is the budget available *after* paying purchase_a, for cups of this machine and items from dp.
            for (long long current_j_for_cups_and_prev_items = r; 
                 current_j_for_cups_and_prev_items <= C_budget - purchase_a; 
                 current_j_for_cups_and_prev_items += cup_b) {

                if (current_j_for_cups_and_prev_items < 0) continue; 

                // Add dp[current_j_for_cups_and_prev_items] to deque consideration
                // This dp state is from *before* this machine
                if (dp[current_j_for_cups_and_prev_items].happiness != -1) {
                    long long current_metric = dp[current_j_for_cups_and_prev_items].happiness 
                                             - (current_j_for_cups_and_prev_items / cup_b) * cup_c_val;
                    
                    // Maintain deque: remove elements from back that have a strictly smaller metric.
                    // If metrics are equal, keep all of them to sum ways later.
                    while (!dq.empty() && dq.back().metric_value < current_metric) {
                        dq.pop_back();
                    }
                    dq.push_back(DequeNode(current_metric, 
                                  (int)current_j_for_cups_and_prev_items, 
                                  dp[current_j_for_cups_and_prev_items].ways));
                }

                // Use deque to update dp_next_machine
                if (!dq.empty()) {
                    // The front of the deque has the highest metric value because we only pop strictly smaller ones from the back.
                    long long max_metric_at_front = dq.front().metric_value; 
                    long long achieved_happiness_val = max_metric_at_front 
                                                    + (current_j_for_cups_and_prev_items / cup_b) * cup_c_val;
                    
                    int summed_ways_for_this_happiness = 0;
                    // Iterate through elements in deque that share the same optimal metric
                    for (size_t k_dq = 0; k_dq < dq.size(); ++k_dq) {
                        if (dq[k_dq].metric_value == max_metric_at_front) {
                            // Ensure this deque element can form the current_j_for_cups_and_prev_items
                            // Number of cups = (current_j_for_cups_and_prev_items - dq[k_dq].original_budget_y) / cup_b
                            // This must be non-negative. original_budget_y <= current_j_for_cups_and_prev_items.
                            // This is implicitly handled as dq[k_dq].original_budget_y was added at or before current_j_for_cups_and_prev_items
                            // and elements are processed in increasing order of current_j_for_cups_and_prev_items.
                            if (dq[k_dq].original_budget_y <= current_j_for_cups_and_prev_items) { // Defensive check
                                summed_ways_for_this_happiness = (summed_ways_for_this_happiness + dq[k_dq].ways_from_y) % MOD;
                            }
                        } else {
                            // Since deque's metric_value is non-increasing from front (all elements with max_metric_at_front are at the beginning),
                            // we can break if we see a smaller metric.
                            break; 
                        }
                    }
                    
                    long long target_total_budget = purchase_a + current_j_for_cups_and_prev_items;

                    if (achieved_happiness_val > dp_next_machine[target_total_budget].happiness) {
                        dp_next_machine[target_total_budget].happiness = achieved_happiness_val;
                        dp_next_machine[target_total_budget].ways = summed_ways_for_this_happiness;
                    } else if (achieved_happiness_val == dp_next_machine[target_total_budget].happiness && achieved_happiness_val != -1) {
                        dp_next_machine[target_total_budget].ways = (dp_next_machine[target_total_budget].ways + summed_ways_for_this_happiness) % MOD;
                    }
                }
            }
        }
        dp = dp_next_machine; // Update main dp table for the next machine/item
    }

    long long max_overall_happiness = 0;
    for (long long cost = 0; cost <= C_budget; ++cost) {
        if (dp[cost].happiness > max_overall_happiness) {
            max_overall_happiness = dp[cost].happiness;
        }
    }
    
    if (max_overall_happiness == 0) {
        bool can_achieve_positive_happiness = false;
        for (long long cost = 0; cost <= C_budget; ++cost) {
            if (dp[cost].happiness > 0) {
                can_achieve_positive_happiness = true;
                break;
            }
        }

        if (!can_achieve_positive_happiness) { 
            vector<int> dp_zero_ways(C_budget + 1, 0);
            dp_zero_ways[0] = 1; 

            for (const auto& machine : coffee_machines) {
                if (machine.purchase_cost > 0) { // Avoid issues if purchase_cost is 0, though constraints say >=1
                    for (long long cost_val = C_budget; cost_val >= machine.purchase_cost; --cost_val) {
                        dp_zero_ways[cost_val] = (dp_zero_ways[cost_val] + dp_zero_ways[cost_val - machine.purchase_cost]) % MOD;
                    }
                }
            }
            
            long long total_zero_happiness_ways = 0;
            for (long long cost_val = 0; cost_val <= C_budget; ++cost_val) {
                 total_zero_happiness_ways = (total_zero_happiness_ways + dp_zero_ways[cost_val]) % MOD;
            }
            
            if (m_coffee == 0 && n_choc == 0 && C_budget >=0 ) {
                total_zero_happiness_ways = 1;
            } else if (m_coffee > 0 && total_zero_happiness_ways == 0 && dp_zero_ways[0] == 1 && C_budget >=0){ 
                 // If there are machines but none affordable, sum should still be 1 (from dp_zero_ways[0])
                 // This case might be covered if loop for sum starts from 0.
                 // If total_zero_happiness_ways became 0 but dp_zero_ways[0] was 1.
                 bool only_unaffordable_machines = true;
                 if (m_coffee > 0) {
                    for(const auto& m : coffee_machines) if(m.purchase_cost <= C_budget) only_unaffordable_machines = false;
                 } else { // no coffee machines
                    only_unaffordable_machines = false; // N/A
                 }
                 if (only_unaffordable_machines && m_coffee > 0) total_zero_happiness_ways = 1;


            } else if (total_zero_happiness_ways == 0 && C_budget >=0) { 
                total_zero_happiness_ways = 1;
             }
            cout << 0 << " " << total_zero_happiness_ways << endl;
        } else { 
            long long final_ways = 0;
            for (long long cost = 0; cost <= C_budget; ++cost) {
                if (dp[cost].happiness == 0) { 
                    final_ways = (final_ways + dp[cost].ways) % MOD;
                }
            }
            if (final_ways == 0 && max_overall_happiness == 0) final_ways = 1; 
            cout << 0 << " " << final_ways << endl;
        }
    } else { 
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
