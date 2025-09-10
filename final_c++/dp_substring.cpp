#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // 用於 std::min
#include <limits>    // 用於 std::numeric_limits
#include <iomanip>   // 用於 std::setw，方便排版

// 定義一個列舉 (enum) 來表示編輯操作的類型
enum class Operation {
    NONE,   // 未定義
    MATCH,  // 匹配或替換
    INSERT, // 插入
    DELETE  // 刪除
};

// 儲存格 (Cell) 的結構，用來存放動態規劃表格中的每個元素
struct Cell {
    int cost = 0;
    Operation parent = Operation::NONE;
};

// (可選) 印出整個動態規劃矩陣，方便除錯和驗證
void print_matrix(const std::vector <std::vector <Cell> >& m) {
    std::cout << "--- 動態規劃矩陣 ---" << std::endl;
    for (size_t i = 0; i < m.size(); ++i) {
        for (size_t j = 0; j < m[i].size(); ++j) {
            std::cout << std::setw(3) << m[i][j].cost;
        }
        std::cout << std::endl;
    }
    std::cout << "----------------------" << std::endl;
}

// 尋找目標儲存格的函式
// 遍歷動態規劃表格的最後一列，找出成本最低的儲存格
std::vector <int> goal_cell(const std::vector <std::vector <Cell> >& m, const std::string& s) {
    int s_len = s.length();
    int min_cost = std::numeric_limits<int>::max();
    int goal_j = 0;

    // 從 j=0 開始遍歷最後一列 (m[s_len])，尋找成本最小的儲存格
    // 如果有多個相同的最小值，此邏輯會回傳第一個找到的
    for (int j = 0; j < m[s_len].size(); ++j) {
        if (m[s_len][j].cost < min_cost) {
            min_cost = m[s_len][j].cost;
            goal_j = j;
        }
    }
    std::vector<int> result;
    result.push_back(s_len);
    result.push_back(goal_j);
    return result;
}

// 字串比較函式，回傳目標儲存格的座標 {row, col}
std::vector <int> string_compare(const std::string& s, const std::string& t, std::vector <std::vector <Cell> >& m) {
    int s_len = s.length();
    int t_len = t.length();

    // --- 初始化表格 ---
    // 初始化第一列：代表將 s 的前 i 個字元變為空字串，需要 i 次刪除
    for (int i = 0; i <= s_len; ++i) {
        m[i][0].cost = i;
        m[i][0].parent = Operation::DELETE;
    }
    // 初始化第一列：從空字串變為 t 的子字串
    // 在近似搜尋中，我們可以從 t 的任何位置開始匹配，所以成本為 0
    for (int j = 0; j <= t_len; ++j) {
        m[0][j].cost = 0;
        m[0][j].parent = Operation::INSERT;
    }

    // --- 填滿表格 ---
    for (int i = 1; i <= s_len; ++i) {
        for (int j = 1; j <= t_len; ++j) {
            // 1. 匹配/替換成本：來自左上角。字元相同成本+0，不同則+1
            int match_cost = m[i - 1][j - 1].cost + (s[i - 1] == t[j - 1] ? 0 : 1);
            // 2. 插入成本：來自左方，成本+1
            int insert_cost = m[i][j - 1].cost + 1;
            // 3. 刪除成本：來自上方，成本+1
            int delete_cost = m[i - 1][j].cost + 1;

            // 找出三種操作中的最小成本
            m[i][j].cost = std::min(match_cost, std::min(insert_cost, delete_cost));

            // 記錄導致最小成本的操作
            if (m[i][j].cost == match_cost) {
                m[i][j].parent = Operation::MATCH;
            } else if (m[i][j].cost == delete_cost) { // 優先級可自訂，此處讓刪除優先於插入
                m[i][j].parent = Operation::DELETE;
            } else {
                m[i][j].parent = Operation::INSERT;
            }
        }
    }
    
    // 找出並回傳成本最低的目標儲存格座標
    return goal_cell(m, s);
}

int main() {
    // 定義要比較的兩個字串
    std::string s = "shot";
    //std::string t = "The movie opens with a dreamy shot of a sunset";
    std::string t = "This shop is perfect for all sorts of sport";


    

    // 建立動態規劃表格
    std::vector <std::vector <Cell> > m(s.length() + 1, std::vector <Cell>(t.length() + 1));

    // 執行字串比較，獲取目標儲存格的座標
    std::vector <int> goal = string_compare(s, t, m);
    
    // 從目標座標回推子字串的起始位置
    // goal[1] 是匹配在 t 中結束的位置 (索引)
    // s.length() 是匹配字串的長度
    int substring_start_index = goal[1] - s.length();
    // 建立子字串
    std::string matched_substring = t.substr(substring_start_index, s.length());

    // 依照您提供的 Python 腳本格式輸出結果
    std::cout << "[" << goal[0] << ", " << goal[1] << "] " << matched_substring << std::endl;
    std::cout << m[goal[0]][goal[1]].cost << std::endl;

    // 如果需要，可以取消以下註解來印出完整的 DP 矩陣進行比對
    // print_matrix(m);
    
    return 0;
}