#include <stdio.h>
#include <ctype.h>

#define MAX_LENGTH 50
#define HEX_ARRAY_SIZE 17

int operatorSymbol[MAX_LENGTH];
int answer[MAX_LENGTH];
int twoAnswer[MAX_LENGTH * 4];
char expression[MAX_LENGTH];
char hexDigits[HEX_ARRAY_SIZE] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
int answerSum = 0;

// 將十六進位字符轉為對應的數字
int hexToDecimal(char c) {
    if (isdigit(c)) return c - '0';
    return toupper(c) - 'A' + 10;
}

// 將二進位數組轉換為十進位
int binaryToDecimal(int length) {
    int decimal = 0;
    for (int i = 0; i < length; i++) {
        decimal = (decimal << 1) | twoAnswer[i];
    }
    return decimal;
}

// 處理表達式
void processExpression() {
    int i = 0, k = 0, j = 0;
    while (expression[i] != '\0') {
        // 處理運算符和數字
        if (expression[i] == '+' || expression[i] == '-') {
            operatorSymbol[j++] = (expression[i] == '+') ? 1 : -1;
            i++;
            continue;
        }

        // 處理數字
        if (isdigit(expression[i]) || (toupper(expression[i]) >= 'A' && toupper(expression[i]) <= 'F')) {
            int value = 0;
            while (isdigit(expression[i]) || (toupper(expression[i]) >= 'A' && toupper(expression[i]) <= 'F')) {
                value = (value << 4) + hexToDecimal(expression[i]);
                i++;
            }
            // 將十六進位數字轉為二進位
            for (int b = 3; b >= 0; b--) {
                twoAnswer[k++] = (value >> b) & 1; // 4位元
            }
            operatorSymbol[j++] = 1; // 加入運算符號的預設值
        }
    }

    // 計算答案
    for (int l = 0; l < j; l++) {
        if (operatorSymbol[l] != 0) {
            answerSum += operatorSymbol[l] * binaryToDecimal(k);
        }
    }
}

// 輸出十六進位格式的數字
void printHex(int num) {
    printf("0x");
    if (num < 0) {
        num = -num;
        putchar('-');
    }

    char result[8];
    int index = 0;

    do {
        result[index++] = hexDigits[num % 16];
        num /= 16;
    } while (num > 0);

    // 反轉結果
    for (int i = index - 1; i >= 0; i--) {
        putchar(result[i]);
    }
    putchar('\n');
}

int main() {
    scanf("%s", expression);
    processExpression();
    printHex(answerSum);
    return 0;
}
