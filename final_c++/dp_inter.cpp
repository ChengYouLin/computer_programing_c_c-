#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// 檢查 z 是否是 x 和 y 的 interleaving（交錯組合）
bool is_interleaved(const string& x, const string& y, const string& z) {
    int m = x.length(), n = y.length();

    // 若長度不符合，直接回傳 false
    if (z.length() != m + n) return false;

    // 建立 DP 表格，大小為 (m+1)x(n+1)
    vector<vector<bool> > T(m + 1, vector<bool>(n + 1, false));

    // 起點：空字串對應空字串
    T[0][0] = true;

    // 初始化第一列（只用 y 來湊 z 的前 j 個字）
    for (int j = 1; j <= n; ++j) {
        T[0][j] = T[0][j - 1] && (y[j - 1] == z[j - 1]);
    }

    // 初始化第一欄（只用 x 來湊 z 的前 i 個字）
    for (int i = 1; i <= m; ++i) {
        T[i][0] = T[i - 1][0] && (x[i - 1] == z[i - 1]);
    }

    // 填表格
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            int k = i + j - 1;
            T[i][j] = (T[i - 1][j] && x[i - 1] == z[k]) ||
                      (T[i][j - 1] && y[j - 1] == z[k]);
        }
    }

    // 輸出 DP 表格
    cout << "\nDP 表格:\n";
    for (int i = 0; i <= m; ++i) {
        for (int j = 0; j <= n; ++j) {
            cout << setw(5) << (T[i][j] ? "T" : "F");
        }
        cout << endl;
    }

    return T[m][n];
}

int main() {
    string x = "aab";
    string y = "axy";
    string z = "aaxaby";

    bool result = is_interleaved(x, y, z);
    cout << "\n是否為 interleaving: " << (result ? "是" : "否") << endl;

    return 0;
}