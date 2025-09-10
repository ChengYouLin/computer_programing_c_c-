#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// 每個格子只記錄最小成本即可
struct Cell {
    int cost = 0;
};

// 尋找最後一列中成本最小的位置
vector<int> goal_cell(const vector<vector<Cell> >& m, const string& s) {
    int s_len = s.length();
    int min_cost = numeric_limits<int>::max();
    int goal_j = 0;

    for (int j = 0; j < m[s_len].size(); ++j) {
        if (m[s_len][j].cost < min_cost) {
            min_cost = m[s_len][j].cost;
            goal_j = j;
        }
    }

    vector<int> result;
    result.push_back(s_len);
    result.push_back(goal_j);
    return result;
}

// 主要字串比對邏輯，只用 cost 計算，不記錄操作路徑
vector<int> string_compare(const string& s, const string& t, vector<vector<Cell> >& m) {
    int s_len = s.length();
    int t_len = t.length();

    // 初始化第一列（刪除所有 s 的字元）
    for (int i = 0; i <= s_len; ++i) {
        m[i][0].cost = i;
    }

    // 初始化第一行（空字串比對 t 任意前綴，成本視為 0）
    for (int j = 0; j <= t_len; ++j) {
        m[0][j].cost = 0;
    }

    // 填表格
    for (int i = 1; i <= s_len; ++i) {
        for (int j = 1; j <= t_len; ++j) {
            int match_cost = m[i - 1][j - 1].cost + (s[i - 1] == t[j - 1] ? 0 : 1);
            int insert_cost = m[i][j - 1].cost + 1;
            int delete_cost = m[i - 1][j].cost + 1;
            m[i][j].cost = min(match_cost, min(insert_cost, delete_cost));
        }
    }

    return goal_cell(m, s);
}

int main() {
    string s = "shot";
    string t = "This shop is perfect for all sorts of sport";
    //string t = "This shop is perfect for all sorts of sport";


    vector<vector<Cell> > m(s.length() + 1, vector<Cell>(t.length() + 1));

    vector<int> goal = string_compare(s, t, m);

    int start_index = goal[1] - s.length();
    string matched_substring = t.substr(start_index, s.length());

    cout << "[" << goal[0] << ", " << goal[1] << "] " << matched_substring << endl;
    cout << m[goal[0]][goal[1]].cost << endl;

    return 0;
}
