#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

long long evaluateExpression(const char expr[], int *index);
long long evaluateFunction(const char expr[], int *index);

int main() {
    char expression[1000000];
    scanf("%s", expression);

    int index = 0;
    long long result = evaluateExpression(expression, &index);

    if (result < 0) {
        printf("-0x%llX\n", -result);
    } else {
        printf("0x%llX\n", result);
    }

    return 0;
}

long long evaluateExpression(const char expr[], int *index) {
    long long currentResult = 0;
    int sign = 1;

    while (expr[*index] != '\0' && expr[*index] != ')') {
        if (expr[*index] == '+') {
            sign = 1;
            (*index)++;
        } else if (expr[*index] == '-') {
            sign = -1;
            (*index)++;
        } else if (expr[*index] == 'f') {
            *index += 2;  // Skip "f("
            long long value = evaluateFunction(expr, index);
            currentResult += sign * value;
        } else if (expr[*index] == '(') {
            (*index)++;
            long long value = evaluateExpression(expr, index);
            currentResult += sign * value;
        } else if (isxdigit(expr[*index])) {
            char hexNum[5] = {0};
            int hexIndex = 0;
            while (isxdigit(expr[*index]) && hexIndex < 4) {
                hexNum[hexIndex++] = expr[*index];
                (*index)++;
            }
            long long value = strtol(hexNum, NULL, 16);
            currentResult += sign * value;
        }
    }

    if (expr[*index] == ')') {
        (*index)++;
    }

    return currentResult;
}

long long evaluateFunction(const char expr[], int *index) {
    long long exprValue = evaluateExpression(expr, index);

    int digitSum = 0;
    unsigned long long tempValue = exprValue < 0 ? -exprValue : exprValue;

    while (tempValue > 0) {
        digitSum += tempValue % 16;
        tempValue /= 16;
    }

    return digitSum;
}