#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

// 1️⃣ 是否能到終點？
bool canReachEnd(const vector<int>& nums) {
    int farthest = 0;
    for (int i = 0; i < nums.size(); ++i) {
        if (i > farthest) return false;
        farthest = max(farthest, i + nums[i]);
    }
    return true;
}

// 2️⃣ 最少跳幾次（BFS解法）
//curr_end: 目前這一跳可以到達的最大邊界（類似 BFS 的一層）
//farthest: 探索從目前層內所有點能到的下一層最遠邊界
//jumps: 紀錄跳躍次數


int minJumpsToEnd(const vector<int>& nums) {
    int n = nums.size();
    if (n <= 1) return 0;

    int jumps = 0, curr_end = 0, farthest = 0;

    for (int i = 0; i < n - 1; ++i) {
        farthest = max(farthest, i + nums[i]);
        if (i == curr_end) {
            ++jumps;
            curr_end = farthest;
            if (curr_end >= n - 1) break;
        }
    }
    return (curr_end >= n - 1) ? jumps : -1;
}

// 3️⃣ 回傳一條合法的跳躍路徑
//問題： 回傳一組合法跳法的路徑索引（不是最短，但要能到）
//演算法：Greedy + 選擇最佳下個點
//核心狀態：
// i: 當前位置
// next: 下一個要跳的位置
// 在 i+1 ~ i+nums[i] 範圍中選擇 j，使 j + nums[j] 最大
vector<int> getOneValidPath(const vector<int>& nums) {
    int n = nums.size();
    vector<int> path;
    int i = 0;

    while (i < n - 1) {
        path.push_back(i);
        int maxReach = i + nums[i];
        if (maxReach >= n - 1) {
            path.push_back(n - 1);
            return path;
        }

        int next = i;
        for (int j = i + 1; j <= maxReach; ++j) {
            if (j + nums[j] > next + nums[next]) {
                next = j;
            }
        }

        if (next == i) break; // 卡住了
        i = next;
    }

    if (path.back() != n - 1) path.clear(); // 無法到達
    return path;
}

int main() {
    vector<int> nums;
    nums.push_back(2);
    nums.push_back(3);
    nums.push_back(1);
    nums.push_back(1);
    nums.push_back(4); // 🔁 測試資料可改

    // 1. 判斷能否到達終點
    cout << "Can reach end? " << (canReachEnd(nums) ? "Yes" : "No") << "\n";

    // 2. 最少跳幾次？
    int jumps = minJumpsToEnd(nums);
    if (jumps != -1)
        cout << "Minimum jumps: " << jumps << "\n";
    else
        cout << "Cannot reach the end!\n";

    // 3. 一條合法路徑（如果存在）
    vector<int> path = getOneValidPath(nums);
    if (!path.empty()) {
        cout << "One valid path: ";
        for (int i = 0; i < path.size(); ++i) cout << path[i] << " ";
        cout << "\n";
    } else {
        cout << "No valid path to reach the end.\n";
    }

    return 0;
}
