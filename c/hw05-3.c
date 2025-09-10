#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100000
#define HEX_BASE 16

char expression[MAX_LENGTH];
int operatorSymbol[MAX_LENGTH];
int answer[MAX_LENGTH];
int twoAnswer[MAX_LENGTH * 4];
int answerChar[MAX_LENGTH * 4];
char sixteenNumber[] = "0123456789ABCDEF";
char *twoNumber[] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                     "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};

void processExpression();
void handleFunction();
int convertToDecimal(int length);
void convertToBinary(int num);

int main() {
    scanf("%s", expression);
    processExpression();
    return 0;
}

void processExpression() {
    int i = 0, j = 0, k = 0, a = 0, length = 0, answerSum = 0;
    char inputValue[MAX_LENGTH];

    // 初始化操作符號
    operatorSymbol[j++] = (expression[i] == '-') ? -1 : 1;
    if (expression[i] == '-') i++;

    while (expression[i] != '\0') {
        if (isdigit(expression[i]) || (expression[i] >= 'A' && expression[i] <= 'F')) {
            inputValue[k++] = expression[i];
        } else if (expression[i] == '+' || expression[i] == '-') {
            operatorSymbol[j++] = (expression[i] == '+') ? 1 : -1;
            inputValue[k++] = '/';
        }
        i++;
    }
    inputValue[k] = '/';

    i = k = 0;
    while (inputValue[k] != '\0') {
        length = 0;
        while (inputValue[k] != '/') {
            int idx = (isdigit(inputValue[k])) ? inputValue[k] - '0' : inputValue[k] - 'A' + 10;
            for (int l = 0; l < 4; l++) {
                twoAnswer[i++] = twoNumber[idx][l] - '0';
            }
            length += 4;
            k++;
        }
        k++;
        answer[a++] = convertToDecimal(length - 1);
        i = 0; // reset for next number
    }

    for (int l = 0; l < a; l++) {
        answerSum += operatorSymbol[l] * answer[l];
    }

    printf("Sum: %d\n", answerSum);
    printf("Hex: %s%X\n", (answerSum < 0) ? "-0x" : "0x", abs(answerSum));
}

int convertToDecimal(int length) {
    int decimal = 0;
    for (int i = 0; i <= length; i++) {
        decimal = decimal * 2 + twoAnswer[i];
    }
    return decimal;
}