#include <iostream>
#include <vector>
#include <string>

using namespace std;

// 表示 DP 表格中的每個 cell
struct Cell {
    int cost;        // 到這個 cell 的最小編輯成本
    string parent;   // 從哪個操作來的（MATCH / INSERT / DELETE / "" 初始）

    Cell() : cost(0), parent("") {}

    string toString() const {
        return to_string(cost) + "[" + (parent.empty() ? "-" : parent.substr(0,1)) + "]";
    }
};

// 初始化 DP 表格的第一列與第一行
void init_matrix(vector<vector<Cell> >& m, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (i == 0) {
                m[i][j].cost = j;         // 第 0 列代表空字串對比 t 前 j 個字元
                if (j > 0) m[i][j].parent = "INSERT";
            }
            if (j == 0) {
                m[i][j].cost = i;         // 第 0 行代表空字串對比 s 前 i 個字元
                if (i > 0) m[i][j].parent = "DELETE";
            }
        }
    }
}

// 回溯並輸出操作路徑（遞迴）
void reconstruct_path(const vector<vector<Cell> >& m, const string& s, const string& t, int i, int j, vector<char>& path) {
    if (i == 0 && j == 0) return;

    string op = m[i][j].parent;
    if (op == "MATCH") {
        reconstruct_path(m, s, t, i - 1, j - 1, path);
        path.push_back(s[i-1] == t[j-1] ? 'M' : 'S');
    } else if (op == "INSERT") {
        reconstruct_path(m, s, t, i, j - 1, path);
        path.push_back('I');
    } else if (op == "DELETE") {
        reconstruct_path(m, s, t, i - 1, j, path);
        path.push_back('D');
    }
}

// 主演算法：計算最小編輯距離並填 DP 表格
int string_compare(const string& s, const string& t, vector<vector<Cell> >& m) {
    int rows = s.length() + 1;
    int cols = t.length() + 1;

    init_matrix(m, rows, cols);

    for (int i = 1; i < rows; ++i) {
        for (int j = 1; j < cols; ++j) {
            int match_cost = m[i-1][j-1].cost + (s[i-1] == t[j-1] ? 0 : 1);
            int insert_cost = m[i][j-1].cost + 1;
            int delete_cost = m[i-1][j].cost + 1;

            // 選擇最小成本操作
            int min_cost = match_cost;
            string best_op = "MATCH";
            if (insert_cost < min_cost) {
                min_cost = insert_cost;
                best_op = "INSERT";
            }
            if (delete_cost < min_cost) {
                min_cost = delete_cost;
                best_op = "DELETE";
            }

            m[i][j].cost = min_cost;
            m[i][j].parent = best_op;
        }
    }

    return m[rows - 1][cols - 1].cost;
}

int main() {
    string s = "shot";
    string t = "sport";

    int rows = s.length() + 1;
    int cols = t.length() + 1;

    // 建立 DP 表格
    vector<vector<Cell> > m(rows, vector<Cell>(cols));

    // 計算編輯距離
    int cost = string_compare(s, t, m);

    // 輸出 DP 表格
    cout << "DP 表格：\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cout << m[i][j].toString() << " ";
        }
        cout << "\n";
    }

    // 輸出操作路徑
    vector<char> path;
    reconstruct_path(m, s, t, rows - 1, cols - 1, path);

    cout << "操作路徑：";
    for (char c : path) cout << c << " ";
    cout << "\n";

    cout << "最小編輯距離: " << cost << endl;

    return 0;
}
