#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// 處理輸入的值，且直接返回計算結果
int evaluateExpression(const char expr[], int index, long long *result);

// 計算函數 f()，從index開始，並返回計算結果
long long evaluateFunction(const char expr[], int index, long long *result);

int main() {

    char expression[1000000];
    scanf("%s", expression);

    int index = 0;  // 當前處理的index
    long long result = 0; // 最終計算結果
    
    // 計算表達式，並讓他可以直接控制result
    index = evaluateExpression(expression, index, &result);

    if (result < 0) {
        printf("-0x%llX\n", -result);
    } else {
        printf("0x%llX\n", result);
    }

}

// 遞迴解析並計算一個表達式。
int evaluateExpression(const char expr[], int index, long long *result) {
    long long currentResult = 0; // 暫存結果
    int sign = 1;          // 紀錄正負號

    // 如果是右括號，就停止，把index回傳，這樣可以處理被包住很多很多的括號，和f()
    while (expr[index] != '\0' && expr[index] != ')') {
        if (expr[index] == '+') {
            sign = 1;
            index++;
        } else if (expr[index] == '-') {
            sign = -1;
            index++;
        } else if (expr[index] == 'f') {
            index += 2; // 跳過 "f("
            long long value = 0; // 暫存這個f()的計算結果

            // 處理 f() 的計算，並更新 index
            index = evaluateFunction(expr, index, &value);
            currentResult += sign * value;

    
        } else if (expr[index] == '(') {
            index++;
            long long value = 0; 

            // 處理超多被包住的括號
            index = evaluateExpression(expr, index, &value);
            currentResult += sign * value; // 如果括號外面是負號，他會從前行把值assign給value，再從這行assign給currentResult
        } else if (isxdigit(expr[index])) {
            // 檢查是不是十六進位的數字


            char hexNum[5]; // 暫存十六進制數字字串
            int hexIndex = 0; 

            // 處理最多四位的十六進制數字
            while (isxdigit(expr[index]) && hexIndex < 4) {
                hexNum[hexIndex] = expr[index];
                hexIndex++;
                index++;
            }

            hexNum[hexIndex] = '\0'; // 結束字元陣列。

            // 處理十六進制數字字串轉換為整數（用 strtol）            
            long long value = strtol(hexNum, NULL, 16);

            currentResult += sign * value; // 根據 sign 更新當前結果。
        }
    }

    *result = currentResult; // 回傳給呼叫的地方的result（包含main） 當前表達式的計算結果
    return index + 1; // 返回更新後的索引，並跳過 ')'
}

// 計算函數 f 的數位和。
long long evaluateFunction(const char expr[], int index, long long *result) {
    long long exprValue = 0; // 暫存函數內部表達式的計算結果
    index = evaluateExpression(expr, index, &exprValue);

    int digitSum = 0; // 計算數位和。
    unsigned long long tempValue; // 暫存 exprValue 的絕對值
    if (exprValue < 0) {
        tempValue = -exprValue; 
    } else {
        tempValue = exprValue;  
    }

    while (tempValue > 0) {
        digitSum += tempValue % 16;
        tempValue /= 16; 
    }

    *result = digitSum; // 回傳給呼叫的地方的result（包含main） 當前表達式的計算結果
    
    return index; // 回傳給呼叫的地方的result（包含main） 當前表達式的計算結果
}