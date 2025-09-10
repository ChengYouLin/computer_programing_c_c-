#include <iostream>
#include <vector>

using namespace std;

// 動態規劃計算 Fibonacci 第 n 項
int fib_d(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;

    vector<int> F(n + 1);
    F[0] = 0;
    F[1] = 1;

    for (int i = 2; i <= n; ++i) {
        F[i] = F[i - 1] + F[i - 2];
    }

    return F[n];
}

int main() {
    int n;
    cout << "請輸入 n：";
    cin >> n;

    int result = fib_d(n);
    cout << "Fibonacci(" << n << ") = " << result << endl;

    return 0;
}
