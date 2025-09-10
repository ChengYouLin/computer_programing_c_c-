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
    int buyCost;
    int cupCost;
    int cupJoy;
};

struct State {
    long long joy;
    int count;

    State() : joy(-1), count(0) {} // 初始值設為 -1 代表還沒填過
};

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

    // 處理巧克力：只能買一次
    for (auto& choco : chocos) {
        for (long long money = budget; money >= choco.price; --money) {
            if (dp[money - choco.price].joy != -1) {
                long long newJoy = dp[money - choco.price].joy + choco.joy;
                int ways = dp[money - choco.price].count;

                if (newJoy > dp[money].joy) {
                    dp[money].joy = newJoy;
                    dp[money].count = ways;
                } else if (newJoy == dp[money].joy) {
                    dp[money].count = (dp[money].count + ways) % MOD;
                }
            }
        }
    }

    // 處理咖啡機：可買一台，多次沖泡
    for (auto& machine : coffees) {
        for (long long totalMoney = budget; totalMoney >= 0; --totalMoney) {
            for (int cups = 0; ; ++cups) {
                long long totalCost = machine.buyCost + (long long)cups * machine.cupCost;
                long long totalJoy = (long long)cups * machine.cupJoy;

                if (totalCost > totalMoney) break;

                long long prevMoney = totalMoney - totalCost;
                if (dp[prevMoney].joy != -1) {
                    long long combinedJoy = dp[prevMoney].joy + totalJoy;
                    int ways = dp[prevMoney].count;

                    if (combinedJoy > dp[totalMoney].joy) {
                        dp[totalMoney].joy = combinedJoy;
                        dp[totalMoney].count = ways;
                    } else if (combinedJoy == dp[totalMoney].joy) {
                        dp[totalMoney].count = (dp[totalMoney].count + ways) % MOD;
                    }
                }

                if (machine.cupCost == 0 && cups > 0) break; // 防止無限迴圈
            }
        }
    }

    // 找出最大快樂值
    long long maxJoy = 0;
    for (long long money = 0; money <= budget; ++money) {
        maxJoy = max(maxJoy, dp[money].joy);
    }

    if (maxJoy == 0 && coffeeCount > 0) {
        vector<int> zeroJoyWays(budget + 1, 0);
        zeroJoyWays[0] = 1;

        for (auto& machine : coffees) {
            if (machine.buyCost == 0) continue;
            for (long long money = budget; money >= machine.buyCost; --money) {
                zeroJoyWays[money] = (zeroJoyWays[money] + zeroJoyWays[money - machine.buyCost]) % MOD;
            }
        }

        long long totalWays = 0;
        bool possible = false;

        for (auto& choco : chocos) {
            if (choco.joy > 0 && choco.price <= budget) possible = true;
        }
        for (auto& machine : coffees) {
            if (machine.cupJoy > 0 && (machine.buyCost + machine.cupCost) <= budget) possible = true;
        }

        if (!possible) {
            for (long long money = 0; money <= budget; ++money) {
                totalWays = (totalWays + zeroJoyWays[money]) % MOD;
            }
            if (chocoCount == 0 && coffeeCount == 0) totalWays = 1;
            else if (chocoCount > 0 && coffeeCount == 0) totalWays = 1;
            if (totalWays == 0 && budget >= 0) totalWays = 1;
            cout << 0 << " " << totalWays << '\n';
        } else {
            long long ways = 0;
            for (long long money = 0; money <= budget; ++money) {
                if (dp[money].joy == 0) {
                    ways = (ways + dp[money].count) % MOD;
                }
            }
            if (ways == 0) ways = 1;
            cout << 0 << " " << ways << '\n';
        }

    } else {
        long long totalWays = 0;
        for (long long money = 0; money <= budget; ++money) {
            if (dp[money].joy == maxJoy) {
                totalWays = (totalWays + dp[money].count) % MOD;
            }
        }
        if (maxJoy == 0 && totalWays == 0) totalWays = 1;
        cout << maxJoy << " " << totalWays << '\n';
    }

    return 0;
}
