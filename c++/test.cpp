#include <iostream>

using namespace std;

const int MAX_N = 1000005;  // 假設最大 N, M 為 10^6
int a[MAX_N], changes[MAX_N];  // 原始陣列 & 差分陣列 (記錄變化)

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int results[m];  // 儲存所有輸出結果
    int num;
    char op;

    for (int i = 0; i < m; i++) {
        cin >> num >> op;
        int idx = num - 1;  // 轉換為 0-based index

        if (op == 'R') {
            if (num == n) {
                changes[idx] += a[0] / 2;
                changes[0] -= a[0] / 2;
            } else {
                changes[idx] += a[idx + 1] / 2;
                changes[idx + 1] -= a[idx + 1] / 2;
            }
        } else if (op == 'L') {
            if (num == 1) {
                changes[0] += a[n - 1] / 2;
                changes[n - 1] -= a[n - 1] / 2;
            } else {
                changes[idx] += a[idx - 1] / 2;
                changes[idx - 1] -= a[idx - 1] / 2;
            }
        }
        results[i] = a[idx] + changes[idx];  // 計算變更後的值
    }

    // 批量輸出
    for (int i = 0; i < m; i++) {
        cout << results[i] << '\n';
    }

    return 0;
}
