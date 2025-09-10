#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 傳統函數作為比較函數
bool compare(const vector<int>& a, const vector<int>& b) {
    return a[0] < b[0];
}

int main() {
    // 手動初始化 vector，避免使用 C++11 的 initializer_list
    vector<vector<int> > vec;
    vec.push_back(vector<int>(2));
    vec.push_back(vector<int>(2));
    vec.push_back(vector<int>(2));
    vec.push_back(vector<int>(2));

    vec[0][0] = 1; vec[0][1] = 0;
    vec[1][0] = 2; vec[1][1] = 1;
    vec[2][0] = 4; vec[2][1] = 2;
    vec[3][0] = 3; vec[3][1] = 3;

    // 使用 std::sort 排序
    sort(vec.begin(), vec.end(), compare);

    // 輸出結果
    for (size_t i = 0; i < vec.size(); i++) {
        cout << "[" << vec[i][0] << "," << vec[i][1] << "] ";
    }
    cout << endl;

    return 0;
}
