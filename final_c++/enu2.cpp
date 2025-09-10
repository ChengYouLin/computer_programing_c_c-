#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> perm;
    perm.push_back(1);
    perm.push_back(2);
    perm.push_back(3);

    cout << "🔹 所有排列:\n";
    sort(perm.begin(), perm.end()); // 確保從最小排列開始
    do {
        cout << "{ ";
        for (size_t i = 0; i < perm.size(); i++) cout << perm[i] << " ";
        cout << "}\n";
    } while (next_permutation(perm.begin(), perm.end()));


    
    cout << "\n";

    vector<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    arr.push_back(4);
    arr.push_back(5);


    vector<int> bitmask(5, 0);
    // 初始化 bitmask 為 {0, 0, 0, 0, 0}
    // 將前三個元素設為 1，表示選擇這三個元素
    for (int i = 0; i < 3; ++i) bitmask[i] = 1;

    cout << "🔹 所有子集:\n";
    sort(arr.begin(), arr.end()); // 從最小順序開始
    do {
        cout << "{ ";
        for (int i = 0; i < 5; ++i) {
            if (bitmask[i]) cout << arr[i] << " ";
        }
        cout << "}\n";
    } while (prev_permutation(bitmask.begin(), bitmask.end()));

    return 0;
}
