#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // 用於 std::min 和 std::reverse
#include <limits>    // 用於 std::numeric_limits
#include <iomanip>   // 用於 std::setw，方便排版

// 定義一個列舉 (enum) 來表示編輯操作的類型，增加可讀性
enum class Operation {
    NONE,   // 未定義，用於初始狀態
    MATCH,  // 匹配
    INSERT, // 插入
    DELETE  // 刪除
};

// 定義儲存格 (Cell) 的結構，用來存放動態規劃表格中的每個元素
struct Cell {
    int cost = 0; // 到達此儲存格的最小成本
    Operation parent = Operation::NONE; // 導致最小成本的操作類型
};

// LCS 函式，負責填滿整個動態規劃表格
void lcs_calculate(const std::string& s, const std::string& t, std::vector <std::vector <Cell> >& m) {
    const int s_len = s.length();
    const int t_len = t.length();
    const int infinity = std::numeric_limits<int>::max(); // 代表無限大成本

    // --- 初始化表格 ---
    // 初始化第一列 (代表將 s 的前 i 個字元刪除)
    for (int i = 0; i <= s_len; ++i) {
        m[i][0].cost = i;
        if (i > 0) m[i][0].parent = Operation::DELETE;
    }
    // 初始化第一列 (代表將 t 的前 j 個字元插入)
    for (int j = 0; j <= t_len; ++j) {
        m[0][j].cost = j;
        if (j > 0) m[0][j].parent = Operation::INSERT;
    }
    // 左上角儲存格無父節點
    m[0][0].parent = Operation::NONE;

    // --- 核心動態規劃迴圈 ---
    for (int i = 1; i <= s_len; ++i) {
        for (int j = 1; j <= t_len; ++j) {
            // 1. 匹配成本：若字元相同成本為 0，不同則為無限大 (禁止替換)
            int match_cost = m[i - 1][j - 1].cost + (s[i - 1] == t[j - 1] ? 0 : infinity);
            
            // 2. 插入成本：來自左方儲存格，成本+1
            int insert_cost = m[i][j - 1].cost + 1;

            // 3. 刪除成本：來自上方儲存格，成本+1
            int delete_cost = m[i - 1][j].cost + 1;

            // 找出三種操作中的最小成本
            m[i][j].cost = std::min(match_cost, std::min(insert_cost, delete_cost));

            // 記錄是哪種操作導致了最小成本
            if (m[i][j].cost == match_cost) {
                m[i][j].parent = Operation::MATCH;
            } else if (m[i][j].cost == delete_cost) {
                // 讓刪除優先於插入 (此處順序可自訂，不影響 LCS 結果)
                m[i][j].parent = Operation::DELETE;
            } else {
                m[i][j].parent = Operation::INSERT;
            }
        }
    }
}

// 遞迴函式，透過回溯 parent 指標來重構 LCS 字串
// 注意：這樣重構的字串會是反向的
std::string reconstruct_lcs_reversed(const std::vector <std::vector <Cell> >& m, const std::string& s, int i, int j) {
    // 基底條件：到達表格的邊界
    if (i == 0 || j == 0) {
        return "";
    }

    // 根據父節點方向進行遞迴
    if (m[i][j].parent == Operation::MATCH) {
        // 如果是匹配，則將當前字元加入結果，並向左上方移動
        return s[i - 1] + reconstruct_lcs_reversed(m, s, i - 1, j - 1);
    } else if (m[i][j].parent == Operation::INSERT) {
        // 如果是插入，則向左方移動
        return reconstruct_lcs_reversed(m, s, i, j - 1);
    } else { // Operation::DELETE
        // 如果是刪除，則向上方移動
        return reconstruct_lcs_reversed(m, s, i - 1, j);
    }
}



int main() {
    // 定義要比較的兩個字串
    std::string s = "shot";
    std::string t = "sport";

    // 建立動態規劃表格 (m)
    // 大小為 (s長度+1) x (t長度+1)
    std::vector <std::vector <Cell> > m(s.length() + 1, std::vector <Cell>(t.length() + 1));

    // 執行 LCS 演算法來填滿表格
    lcs_calculate(s, t, m);



    // 從右下角開始回溯，重構 LCS 字串 (結果會是反的)
    std::string reversed_lcs = reconstruct_lcs_reversed(m, s, s.length(), t.length());
    
    // 將反向的字串反轉回來，得到最終的 LCS
    std::reverse(reversed_lcs.begin(), reversed_lcs.end());

    // 輸出最終結果
    std::cout << "LCS('" << s << "','" << t << "') = " << reversed_lcs << std::endl;

    return 0;
}