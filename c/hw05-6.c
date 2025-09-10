#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int evaluateExpression(const char expr[], int index, int *updatedIndex);
int evaluateFunction(const char expr[], int index, int *updatedIndex);

int main() {
    char expression[1000000];
    scanf("%s", expression);

    int index = 0;
    int updatedIndex = 0;
    int result = evaluateExpression(expression, index, &updatedIndex);

    if (result < 0) {
        printf("-0x%X\n", -result);
    } else {
        printf("0x%X\n", result);
    }
}

// 遞迴解析和計算表達式
int evaluateExpression(const char expr[], int index, int *updatedIndex) {
    int result = 0, sign = 1;
    while (expr[index] != '\0' && expr[index] != ')') {
        if (expr[index] == '+') {
            sign = 1;
            index++;
        } else if (expr[index] == '-') {
            sign = -1;
            index++;
        } else if (expr[index] == 'f') {
            index += 2; // 跳過 "f("
            int value = evaluateFunction(expr, index, &index);
            result += sign * value;
        } else if (expr[index] == '(') {
            index++;
            int value = evaluateExpression(expr, index, &index);
            result += sign * value;
        } else if (isxdigit(expr[index])) {
            char hexNum[5];
            int hexIndex = 0;
            while (isxdigit(expr[index]) && hexIndex < 4) {
                hexNum[hexIndex++] = expr[index++];
            }

            hexNum[hexIndex] = '\0';
            int value = (int)strtol(hexNum, NULL, 16);
            result += sign * value;
        }
    }
    *updatedIndex = index + 1; // 更新索引並跳過 ')'
    return result;
}

// 計算函數f的數位和
int evaluateFunction(const char expr[], int index, int *updatedIndex) {
    int result = evaluateExpression(expr, index, updatedIndex);
    int digitSum = 0;
    while (result > 0) {
        digitSum += result % 16;
        result /= 16;
    }
    return digitSum;
}
