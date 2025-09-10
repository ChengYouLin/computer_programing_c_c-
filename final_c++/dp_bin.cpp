#include <iostream>
#include <vector>

using namespace std;

// 計算 C(n, k) 的動態規劃版本
int binomial_coefficient(int n, int k) {
    vector< vector<int> > bc(n + 1, vector<int>(n + 1, 1)); // 初始為 1

    for (int i = 2; i <= n; ++i) {
        for (int j = 1; j < i; ++j) {
            bc[i][j] = bc[i - 1][j - 1] + bc[i - 1][j];
        }
    }

    return bc[n][k];
}

int main() {
    int n, k;
    cout << "輸入 n 和 k：";
    cin >> n >> k;

    if (k > n || k < 0) {
        cout << "無效輸入，需滿足 0 <= k <= n。\n";
        return 0;
    }

    int result = binomial_coefficient(n, k);
    cout << "C(" << n << ", " << k << ") = " << result << endl;

    return 0;
}
