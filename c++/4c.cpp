#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <unordered_map>
using namespace std;

typedef long long ll;

int n, m;
int a[20];
vector<int> tar;
ll total = 0;
ll fact[18];

// 預計算階乘
void precompute_factorial() {
    fact[0] = 1;
    for (int i = 1; i <= 17; ++i)
        fact[i] = fact[i - 1] * i;
}

// 使用記憶化搜索優化 m=2 的情況
void optimize_m2(const vector<int>& subset_indices) {
    vector<pair<int, int> > elems;
    for (int idx : subset_indices)
        elems.emplace_back(a[idx], idx);
    
    // 按值排序，而不是索引，便於剪枝
    sort(elems.begin(), elems.end());
    
    int len = elems.size();
    
    // 優化 1: 計算所有可能的第一段和，以避免重複計算
    unordered_map<int, int> first_segment_counts;
    for (int mask = 1; mask < (1 << len); ++mask) {
        int sum = 0;
        for (int i = 0; i < len; ++i) {
            if (mask & (1 << i)) {
                sum += elems[i].first;
            }
        }
        if (sum == tar[0]) {
            // 計算子集大小
            int subset_size = __builtin_popcount(mask);
            // 計算排列數量: 選擇子集的方式 * 子集內排列數 * 子集外排列數
            int remaining = len - subset_size;
            
            // 這裡我們還不需要計算具體排列數，只需記錄有多少種分割可以得到第一段和
            first_segment_counts[mask]++;
        }
    }
    
    // 如果沒有符合第一段和的子集，直接返回
    if (first_segment_counts.empty()) return;
    
    // 優化 2: 只為有效的第一段計算排列數
    for (const auto& [mask, count] : first_segment_counts) {
        int complement_mask = ((1 << len) - 1) ^ mask;
        int sum2 = 0;
        for (int i = 0; i < len; ++i) {
            if (complement_mask & (1 << i)) {
                sum2 += elems[i].first;
            }
        }
        
        if (sum2 == tar[1]) {
            int subset_size = __builtin_popcount(mask);
            int remaining = len - subset_size;
            
            // 計算總排列數: 在len個位置中選subset_size個位置放第一段的元素 * 第一段內部排列 * 第二段內部排列
            ll ways = fact[len] / (fact[subset_size] * fact[remaining]);
            ways *= fact[subset_size] * fact[remaining];
            
            total += ways;
        }
    }
}

// 使用動態規劃優化 m=1 的情況
void optimize_m1() {
    // 計算所有可能的子集和
    unordered_map<int, ll> subset_sum_counts;
    
    // 使用動態規劃計算等於目標和的子集數量
    for (int mask = 1; mask < (1 << n); ++mask) {
        int sum = 0;
        int subset_size = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                sum += a[i];
                subset_size++;
            }
        }
        
        if (sum == tar[0]) {
            total += fact[subset_size];
        }
    }
}

void solve() {
    precompute_factorial();
    
    // 優化: 對於 m=1 的情況，使用優化的算法
    if (m == 1) {
        optimize_m1();
        return;
    }
    
    // 優化: 對於 m=2 的情況，使用記憶化搜索
    vector<int> subset;
    for (int mask = 1; mask < (1 << n); ++mask) {
        subset.clear();
        int sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                subset.push_back(i);
                sum += a[i];
            }
        }
        
        int len = subset.size();
        if (len < m) continue;
        
        // 如果總和不等於所有目標和之和，則跳過
        if (sum != tar[0] + tar[1]) continue;
        
        // 使用優化的 m=2 函數
        optimize_m2(subset);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> n >> m;
    for (int i = 0; i < n; ++i) cin >> a[i];
    
    tar.resize(m);
    for (int i = 0; i < m; ++i) cin >> tar[i];
    
    solve();
    cout << total << '\n';
    
    return 0;
}