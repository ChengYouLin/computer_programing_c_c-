#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int hex_digit_sum(int num) {
    int sum = 0;
    while (num > 0) {
        sum += num % 16;
        num /= 16;
    }
    return sum;
}

int evaluate_expression(const char *expr, int *index) {
    int result = 0;
    int sign = 1;
    while (expr[*index] != '\0' && expr[*index] != ')') {
        if (isdigit(expr[*index]) || (expr[*index] >= 'A' && expr[*index] <= 'F')) {
            int value = 0;
            while (isdigit(expr[*index]) || (expr[*index] >= 'A' && expr[*index] <= 'F')) {
                value = value * 16 + (isdigit(expr[*index]) ? expr[*index] - '0' : expr[*index] - 'A' + 10);
                (*index)++;
            }
            result += sign * value;
        } else if (expr[*index] == '+') {
            sign = 1;
            (*index)++;
        } else if (expr[*index] == '-') {
            sign = -1;
            (*index)++;
        } else if (expr[*index] == '(') {
            (*index)++;
            int value = evaluate_expression(expr, index);
            result += sign * value;
        } else if (expr[*index] == 'f') {
            (*index) += 2; // skip "f("
            int value = evaluate_expression(expr, index);
            result += sign * hex_digit_sum(value);
        } else {
            (*index)++;
        }
    }
    if (expr[*index] == ')') {
        (*index)++;
    }
    return result;
}

int main() {
    char expression[1000001];
    scanf("%s", expression);
    
    int index = 0;
    int result = evaluate_expression(expression, &index);
    
    if (result >= 0) {
        printf("0x%X\n", result);
    } else {
        printf("-0x%X\n", -result);
    }
    
    return 0;
}