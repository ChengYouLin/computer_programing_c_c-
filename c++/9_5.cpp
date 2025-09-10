#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

struct Choco {
    int price;
    int joy;
};

struct Coffee {
    int buyCost;    // 購買成本 a_i
    int cupCost;    // 每杯成本 b_i
    int cupJoy;     // 每杯快樂 c_i
};

struct State {
    long long joy;
    int count;

    State() : joy(-1), count(0) {}
};

void update_dp_state(State& target_state, long long new_joy, int new_ways) {
    if (new_joy > target_state.joy) {
        target_state.joy = new_joy;
        target_state.count = new_ways;
    } else if (new_joy == target_state.joy && new_joy != -1) { 
        target_state.count = (target_state.count + new_ways) % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int chocoCount, coffeeCount;
    long long budget;
    cin >> chocoCount >> coffeeCount >> budget;

    vector<Choco> chocos(chocoCount);
    for (int i = 0; i < chocoCount; ++i) {
        cin >> chocos[i].price >> chocos[i].joy;
    }

    vector<Coffee> coffees(coffeeCount);
    for (int i = 0; i < coffeeCount; ++i) {
        cin >> coffees[i].buyCost >> coffees[i].cupCost >> coffees[i].cupJoy;
    }

    vector<State> dp(budget + 1);
    dp[0].joy = 0;
    dp[0].count = 1;

    for (const auto& choco : chocos) {
        for (long long money = budget; money >= choco.price; --money) {
            if (dp[money - choco.price].joy != -1) {
                long long current_new_joy = dp[money - choco.price].joy + choco.joy;
                int current_new_ways = dp[money - choco.price].count;
                update_dp_state(dp[money], current_new_joy, current_new_ways);
            }
        }
    }

    for (const auto& machine : coffees) {
        vector<State> dp_if_machine_used(budget + 1); 
        //只考慮使用當前 machine 的狀態


        for (long long current_total_money = machine.buyCost; current_total_money <= budget; ++current_total_money) {
            if (dp[current_total_money - machine.buyCost].joy != -1) {
                long long joy_from_prev_items = dp[current_total_money - machine.buyCost].joy; 
                int ways_from_prev_items = dp[current_total_money - machine.buyCost].count;
                dp_if_machine_used[current_total_money].joy = joy_from_prev_items;
                dp_if_machine_used[current_total_money].count = ways_from_prev_items;
            }
        }


        for (long long current_total_money = machine.buyCost + machine.cupCost; current_total_money <= budget; ++current_total_money) {
            long long prev_money_for_machine_state = current_total_money - machine.cupCost;
            if (prev_money_for_machine_state >= machine.buyCost) {
                if (dp_if_machine_used[prev_money_for_machine_state].joy != -1) {
                    long long joy_with_one_more_cup = dp_if_machine_used[prev_money_for_machine_state].joy + machine.cupJoy;
                    int ways_for_one_more_cup = dp_if_machine_used[prev_money_for_machine_state].count;
                    update_dp_state(dp_if_machine_used[current_total_money], joy_with_one_more_cup, ways_for_one_more_cup);
                }
            }
        }
        

        for (long long current_total_money = 0; current_total_money <= budget; ++current_total_money) {
            if (dp_if_machine_used[current_total_money].joy != -1) { // 只有當 machine 被有效使用時才考慮合併
                 update_dp_state(dp[current_total_money], dp_if_machine_used[current_total_money].joy, dp_if_machine_used[current_total_money].count);
            }
        }
    }

    long long maxJoy = 0; 
    for (long long money = 0; money <= budget; ++money) {
        if (dp[money].joy > maxJoy) {
             maxJoy = dp[money].joy;
        }
    }

    if (maxJoy == 0) {
        vector<int> zero_purchase_ways(budget + 1, 0);
        zero_purchase_ways[0] = 1; 

        for (const auto& machine : coffees) {
            if (machine.buyCost > 0) { 
                 for (long long money = budget; money >= machine.buyCost; --money) {
                    if (zero_purchase_ways[money - machine.buyCost] > 0) { 
                        zero_purchase_ways[money] = (zero_purchase_ways[money] + zero_purchase_ways[money - machine.buyCost]) % MOD;
                    }
                }
            }
        }
        
        long long total_ways_for_zero_joy = 0;
        for (long long money = 0; money <= budget; ++money) {
             total_ways_for_zero_joy = (total_ways_for_zero_joy + zero_purchase_ways[money]) % MOD;
        }
        
        cout << 0 << " " << total_ways_for_zero_joy << '\n';

    } else { 
        long long totalWays = 0;
        for (long long money = 0; money <= budget; ++money) {
            if (dp[money].joy == maxJoy) {
                totalWays = (totalWays + dp[money].count) % MOD;
            }
        }
        cout << maxJoy << " " << totalWays << '\n';
    }

    return 0;
}
