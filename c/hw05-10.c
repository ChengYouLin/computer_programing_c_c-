#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// 處理輸入的值，且直接返回計算結果
// long long 可以儲存更大的整數值
long long evaluateExpression(const char expr[], int *index);
long long evaluateFunction(const char expr[], int *index);

int main() {

    char expression[1000000];
    scanf("%s", expression);

    int index = 0; // 當前處理的 index 

    // 用long long 去接受結果
    // index 會被更新（指標）
    long long result = evaluateExpression(expression, &index);

    // %llx 可以輸出 long long 的十六進制格式
    if (result < 0) {
        printf("-0x%llX\n", -result);
    } else {
        printf("0x%llX\n", result);
    }

    return 0;
}

long long evaluateExpression(const char expr[], int *index) {
    
    // 紀錄當前的結果
    long long currentResult = 0;
    // 紀錄正負號
    int sign = 1;

    // 如果是右括號，就停止，這樣可以處理被包住很多很多的括號，和f()
    while (expr[*index] != '\0' && expr[*index] != ')') {

        if (expr[*index] == '+') {
            sign = 1;
            (*index)++;
        } else if (expr[*index] == '-') {

            // 包含遇到一開頭就是負號的情況
            sign = -1;
            (*index)++;
        } else if (expr[*index] == 'f') {

            *index += 2;  // Skip "f("

            // 給他總算是，和現在的index(f()裡面的第一個)
            long long value = evaluateFunction(expr, index); // 存這個f()的計算結果
            // 丟入總算是的結果（如果f()又包很多，他會不段執行呼叫現在的函數，以後進先出的概念！
            currentResult += sign * value;

        } else if (expr[*index] == '(') {
            (*index)++;

            // 處理被包住的括號
            long long value = evaluateExpression(expr, index);
            // 跟f()函式一樣
            currentResult += sign * value;

        } else if (isxdigit(expr[*index])) {
            // 檢查是不是十六進位的數字


            char hexNum[5] = {0}; // 暫存十六進制數字字串
            int hexIndex = 0;

            // 處理最多四位的十六進制數字
            while (isxdigit(expr[*index]) && hexIndex < 4) {
                hexNum[hexIndex] = expr[*index];
                (*index)++;
                hexIndex++;
            }
            hexNum[hexIndex] = '\0'; // 結束字元陣列。

            // 處理十六進制數字字串轉換為整數（用 strtol）
            long long value = strtol(hexNum, NULL, 16);
            currentResult += sign * value;
        }
    }

    // 跳過右括號 避免陷入無限循環
    if (expr[*index] == ')') {
        (*index)++;
    }

     // 回傳給呼叫的地方的result（包含main） 當前表達式的計算結果
    return currentResult;
}

long long evaluateFunction(const char expr[], int *index) {

    // 開始處理 f() 裡面的計算，既使包含括號，也會不段從evaluateExpression的判斷是處理
    long long exprValue = evaluateExpression(expr, index);

    // 把正負號忽略（unsigned long long）
    int digitSum = 0; // 計算f()內每位數的和
    unsigned long long tempValue = 0;
    if(exprValue < 0){
        tempValue = -exprValue;
    }else{
        tempValue = exprValue;
    } 

    // 傳回來的exprValue是十進位，
    // 先處理正負號（變成tempValue）
    // 再用曲餘數（16）來抓出這個數的每位數的十六進位數字
    // 16 = 10 // 16%16 = 0  // 16/16=1 // 1%16 = 1
    // 26 = 1A // 26%16 = *10 // 26/16=1 // 1%16 = *1

    while (tempValue > 0) {
        digitSum += tempValue % 16; // 計算
        tempValue /= 16;
    }

    return digitSum;
}