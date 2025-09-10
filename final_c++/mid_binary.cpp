#include <iostream>
#include <vector>
#include <algorithm>

//7 7
//4 4 2 4 3 4 4

//5

//長度為奇數的整數陣列 a，你可以對它做最多 k 次操作，每次操作是 把任一元素加 1。

//在最多 k 次操作內，讓排序後的中位數（median） 變得盡可能大。

using namespace std;

typedef long long ll;

bool isPossible(const vector<int>& a, int n, int k, int x) {
    ll needed = 0;
    for (int i = n / 2; i < n; ++i) {
        if (a[i] < x) {
            // needed = (5-4) + (5-4) + (5-4) + (5-4) = 4
            // 需要增加的次數 = 4
            
            needed += x - a[i]; // 需要的增加量
        }
    }
    return needed <= k;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    sort(a.begin(), a.end());

    // n 為奇數，所以中位數是 a[n / 2]
    // 我們要找的中位數最大值，必須大於等於 a[n / 2]
    // 並且最多可以增加 k 次
    // 所以我們可以用二分搜尋法來找出最大的中位數
    // 初始中位數是 a[n / 2]，最大值是 a[n / 2] + k + 1    
    int left = a[n / 2];      // 中位數初始值
    int right = left + k + 1; // 最大不會超過這個

    int answer = left;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (isPossible(a, n, k, mid)) {
            answer = mid;     // 嘗試更大
            left = mid + 1;
        } else {
            right = mid - 1;  // 太大了，無法達成
        }
    }

    cout << answer << endl;
    return 0;
}
