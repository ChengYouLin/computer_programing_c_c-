#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// 函數宣告：解析並計算一個表達式，從給定的索引開始，並返回計算結果。
// 同時返回更新後的索引，使得上層調用者可以知道解析到哪裡。
int evaluateExpression(const char expr[], int index, int *result);

// 函數宣告：計算函數 f 的數位和，從給定的索引開始，並返回計算結果。
// 同樣返回更新後的索引。
int evaluateFunction(const char expr[], int index, int *result);

int main() {
    // 用來儲存輸入表達式的字元陣列，假設最大長度是 1000000。
    char expression[1000000];
    
    // 使用 scanf 從標準輸入讀取一個字串，並將它儲存在 expression 中。
    scanf("%s", expression);

    int index = 0;  // 用來跟蹤當前解析到的索引位置。
    int result = 0; // 用來儲存整個表達式的最終計算結果。
    
    // 開始解析和計算表達式，初始從索引 0 開始。
    index = evaluateExpression(expression, index, &result);

    // 根據計算結果判斷輸出格式。
    if (result < 0) {
        // 如果結果為負數，輸出負的十六進制格式。
        printf("-0x%X\n", -result);
    } else {
        // 如果結果為非負數，輸出正的十六進制格式。
        printf("0x%X\n", result);
    }

    return 0; // 主函數返回 0 表示正常結束。
}

// 遞迴解析並計算一個表達式。
int evaluateExpression(const char expr[], int index, int *result) {
    long long currentResult = 0; // 暫存當前表達式的計算結果，使用 long long 以避免溢位。
    int sign = 1;          // 用於處理正負號，初始為正。

    // 循環解析表達式，直到遇到結束符號 '\0' 或右括號 ')'
    while (expr[index] != '\0' && expr[index] != ')') {
        if (expr[index] == '+') {
            // 遇到 '+' 則設置 sign 為正，並移動到下一個字元。
            sign = 1;
            index++;
        } else if (expr[index] == '-') {
            // 遇到 '-' 則設置 sign 為負，並移動到下一個字元。
            sign = -1;
            index++;
        } else if (expr[index] == 'f') {
            // 遇到函數 f，則跳過 "f("，並計算函數的值。
            index += 2; // 跳過 "f("
            int value = 0; // 暫存函數計算結果。
            index = evaluateFunction(expr, index, &value);
            currentResult += sign * value; // 根據 sign 更新當前結果。
        } else if (expr[index] == '(') {
            // 遇到 '('，表示一個子表達式，進行遞迴計算。
            index++;
            int value = 0; // 暫存子表達式的計算結果。
            index = evaluateExpression(expr, index, &value);
            currentResult += sign * value; // 根據 sign 更新當前結果。
        } else if (isxdigit(expr[index])) {
            // 遇到十六進制數字，開始解析。
            char hexNum[5]; // 暫存十六進制數字的字元陣列。
            int hexIndex = 0; // 用於填充 hexNum。

            // 循環解析連續的十六進制數字，最多四位。
            while (isxdigit(expr[index]) && hexIndex < 4) {
                hexNum[hexIndex++] = expr[index++];
            }

            hexNum[hexIndex] = '\0'; // 結束字元陣列。

            // 將解析出的十六進制數字字串轉換為整數。
            int value = (int)strtol(hexNum, NULL, 16);
            currentResult += sign * value; // 根據 sign 更新當前結果。
        }
    }

    *result = (int)currentResult; // 通過指標返回當前表達式的計算結果。
    return index + 1; // 返回更新後的索引，並跳過 ')'。
}

// 計算函數 f 的數位和。
int evaluateFunction(const char expr[], int index, int *result) {
    int exprValue = 0; // 暫存函數內部表達式的計算結果。
    index = evaluateExpression(expr, index, &exprValue);

    int digitSum = 0; // 計算數位和。
    int tempValue = exprValue < 0 ? -exprValue : exprValue; // 確保處理負數時不影響結果。

    // 計算數位和
    while (tempValue > 0) {
        digitSum += tempValue % 16; 
        tempValue /= 16; 
    }

    // 如果原始值為負，則數位和應當取負
    *result = digitSum;
    return index; // 返回更新後的索引。
}