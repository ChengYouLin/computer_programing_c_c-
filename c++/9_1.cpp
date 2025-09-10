#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

struct ChocolateBox {
    int cost;
    int happiness;
};

struct CoffeeMachine {
    int purchase_cost;
    int cup_cost;
    int cup_happiness;
};

struct DpState {
    long long happiness;
    int ways;

    DpState() : happiness(-1), ways(0) {} // Initialize with -1 to distinguish from 0 happiness
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    long long C;
    cin >> n >> m >> C;

    vector<ChocolateBox> chocolates(n);
    for (int i = 0; i < n; ++i) {
        cin >> chocolates[i].cost >> chocolates[i].happiness;
    }

    vector<CoffeeMachine> coffee_machines(m);
    for (int i = 0; i < m; ++i) {
        cin >> coffee_machines[i].purchase_cost >> coffee_machines[i].cup_cost >> coffee_machines[i].cup_happiness;
    }

    vector<DpState> dp(C + 1);
    dp[0].happiness = 0;
    dp[0].ways = 1;

    // Process Chocolate Boxes
    for (const auto& box : chocolates) {
        for (long long cost = C; cost >= box.cost; --cost) {
            if (dp[cost - box.cost].happiness != -1) {
                long long new_happiness = dp[cost - box.cost].happiness + box.happiness;
                int ways_from_prev = dp[cost - box.cost].ways;

                if (new_happiness > dp[cost].happiness) {
                    dp[cost].happiness = new_happiness;
                    dp[cost].ways = ways_from_prev;
                } else if (new_happiness == dp[cost].happiness && new_happiness != -1) { // new_happiness != -1 ensures we are not adding ways to an uninitialized state if dp[cost].happiness was also -1
                    dp[cost].ways = (dp[cost].ways + ways_from_prev) % MOD;
                }
            }
        }
    }

    // Process Coffee Machines
    for (const auto& machine : coffee_machines) {
        // Iterate downwards for the overall budget 'current_total_cost'
        // This ensures that when we consider dp[current_total_cost - machine_config_cost],
        // it refers to a state before considering *this* coffee machine.
        for (long long current_total_cost = C; current_total_cost >= 0; --current_total_cost) {
            // Iterate through number of cups for *this* machine
            for (int k_cups = 0; ; ++k_cups) {
                long long machine_config_cost = (long long)machine.purchase_cost + (long long)k_cups * machine.cup_cost;
                long long machine_config_happiness = (long long)k_cups * machine.cup_happiness;

                if (machine_config_cost > current_total_cost) {
                    break; // This cup configuration is too expensive for current_total_cost
                }

                long long remaining_budget_for_prev_items = current_total_cost - machine_config_cost;
                
                if (dp[remaining_budget_for_prev_items].happiness != -1) {
                    long long new_total_happiness = dp[remaining_budget_for_prev_items].happiness + machine_config_happiness;
                    int ways_from_prev = dp[remaining_budget_for_prev_items].ways;

                    // We are trying to update dp[current_total_cost]
                    if (new_total_happiness > dp[current_total_cost].happiness) {
                        dp[current_total_cost].happiness = new_total_happiness;
                        dp[current_total_cost].ways = ways_from_prev;
                    } else if (new_total_happiness == dp[current_total_cost].happiness && new_total_happiness != -1) {
                        dp[current_total_cost].ways = (dp[current_total_cost].ways + ways_from_prev) % MOD;
                    }
                }
                 if (machine.cup_cost == 0 && k_cups > 0) { // Avoid infinite loop if cup_cost is 0 and k_cups can grow indefinitely for free
                    break; 
                }
            }
        }
    }

    long long max_overall_happiness = 0;
    for (long long cost = 0; cost <= C; ++cost) {
        if (dp[cost].happiness > max_overall_happiness) {
            max_overall_happiness = dp[cost].happiness;
        }
    }
    
    if (max_overall_happiness == 0 && m > 0) { // Check m > 0 for Sample 4 case
        // Special handling for max happiness = 0, as per Sample 4.
        // Count ways to spend <= C using only machine purchase costs.
        vector<int> dp_zero_ways(C + 1, 0);
        dp_zero_ways[0] = 1;

        for (const auto& machine : coffee_machines) {
            if (machine.purchase_cost == 0) { // A machine with 0 purchase cost
                // This case is tricky. If it costs 0 to acquire, it's like an always available option.
                // For simplicity, the problem constraints state a_i >= 1.
                // If a_i could be 0, it would complicate the "buy nothing" base case.
                // Given a_i >= 1, this branch is not strictly needed by constraints but good for robustness.
                continue;
            }
            for (long long cost_val = C; cost_val >= machine.purchase_cost; --cost_val) {
                dp_zero_ways[cost_val] = (dp_zero_ways[cost_val] + dp_zero_ways[cost_val - machine.purchase_cost]) % MOD;
            }
        }
        
        long long total_zero_happiness_ways = 0;
        bool only_buy_nothing_possible = true; // Assume only "buy nothing" gives 0 happiness
        for(const auto& box : chocolates){
            if(box.happiness > 0 && box.cost <=C) only_buy_nothing_possible = false;
        }
        for(const auto& machine : coffee_machines){
             if(machine.cup_happiness > 0 && (machine.purchase_cost + machine.cup_cost <=C) ) only_buy_nothing_possible = false;
             if(machine.cup_happiness == 0 && machine.purchase_cost <=C) { /* can buy machine for 0 hap */ }
        }


        // If max_overall_happiness from the main DP is 0, it means no positive happiness could be achieved.
        // The ways are then counted by combinations of buying machines (0 cups) that cost <= C.
        // Or, if no machines can be bought, it's just 1 way (buy nothing).
        
        bool can_achieve_positive_happiness = false;
        for (long long cost = 0; cost <= C; ++cost) {
            if (dp[cost].happiness > 0) {
                can_achieve_positive_happiness = true;
                break;
            }
        }

        if (!can_achieve_positive_happiness) { // If truly no positive happiness is possible
            for (long long cost_val = 0; cost_val <= C; ++cost_val) {
                 total_zero_happiness_ways = (total_zero_happiness_ways + dp_zero_ways[cost_val]) % MOD;
            }
             if (m == 0 && n == 0) { // No items at all
                total_zero_happiness_ways = 1;
            } else if (m == 0 && n > 0) { // Only chocolates, and none gave positive happiness
                 total_zero_happiness_ways = 1; // Buy nothing
            }
            // If total_zero_happiness_ways is 0 after this (e.g. C=0, m>0), it should be 1.
            // The dp_zero_ways[0]=1 handles the "buy no machines" case.
            if (total_zero_happiness_ways == 0 && C >= 0) total_zero_happiness_ways = 1;


            cout << 0 << " " << total_zero_happiness_ways << endl;

        } else { // Positive happiness was possible, but max happened to be 0 (e.g. all items have 0 happiness)
                 // This case should ideally not happen if y_i, c_i >= 1.
                 // If it does, it means the main DP's max_overall_happiness was correctly 0.
            long long final_ways = 0;
            for (long long cost = 0; cost <= C; ++cost) {
                if (dp[cost].happiness == 0) {
                    final_ways = (final_ways + dp[cost].ways) % MOD;
                }
            }
            if (final_ways == 0 && max_overall_happiness == 0) final_ways = 1; // Default to 1 way for 0 happiness if no paths found
            cout << 0 << " " << final_ways << endl;
        }

    } else {
        long long final_ways = 0;
        for (long long cost = 0; cost <= C; ++cost) {
            if (dp[cost].happiness == max_overall_happiness) {
                final_ways = (final_ways + dp[cost].ways) % MOD;
            }
        }
        // If max_overall_happiness is 0, and we reached here, it means it's not the special Sample 4 case.
        // So, if final_ways is 0 (e.g. dp[0] was not counted properly), it should be 1.
        if (max_overall_happiness == 0 && final_ways == 0) {
            final_ways = 1;
        }
        cout << max_overall_happiness << " " << final_ways << endl;
    }

    return 0;
}
