#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "math.h"

#define MAX_LENGTH 100000

int operatorSymbol[MAX_LENGTH];
int answer[MAX_LENGTH];
char expression[MAX_LENGTH];
int twoAnswer[MAX_LENGTH * 4];

char sixteenNumber[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
char twoNumber[16][5] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                         "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};

int parseExpression();
void evaluateExpression(int length);

int main() {
    // 讀取輸入
    scanf("%s", expression);
    int length = parseExpression();

    // 計算結果
    evaluateExpression(length);

}

int parseExpression() {
    // 設定所有的index
    int i = 0, j = 0, k = 0;
    int opIndex = 0; // 運算子的index
    int ansIndex = 0;

    // 處理第一個值可能是負號
    if (expression[0] == '-') {
        operatorSymbol[opIndex] = -1;
    } else {
        operatorSymbol[opIndex] = 1;
    }
    opIndex++;

    // 如果第一個是負號，就從第二個開始
    if (expression[0] == '-') i++; 


    // 整理輸入的內容
    while (expression[i] != '\0') {
        // 處理數字和英文
        if (isdigit(expression[i]) || (expression[i] >= 'A' && expression[i] <= 'F')) {
            int num;
            
            if (isdigit(expression[i])) {
                // 如果是數字
                num = expression[i] - '0'; // 從char 轉為 int
            } else if (expression[i] >= 'A' && expression[i] <= 'F') {
                // 如果是英文
                num = expression[i] - 'A' + 10; 
            } else {
                // 其他情況，這裡可以加上錯誤處理
                num = -1; // 或者處理其他錯誤情況
            }

            int binPos = 4 * ansIndex;

            for (int b = 3; b >= 0; b--) {
                twoAnswer[binPos + b] = (num & 1);
                num >>= 1;
            }
            ansIndex++;
            i++;
            
        } else if (expression[i] == '+' || expression[i] == '-') {

            if (expression[i] == '-') {
                operatorSymbol[opIndex] = -1;
            } else {
                operatorSymbol[opIndex] = 1;
            }
            opIndex++;
            i++;

        } else if (expression[i] == 'f') {
            i += 2;  // 跳過"f("
            int funcSum = 0;
            while (isdigit(expression[i])) {
                funcSum = funcSum * 10 + (expression[i++] - '0');
            }
            answer[opIndex] = funcSum;
            opIndex++;
            i++;  // 跳過 ")"
        } else {
            i++;
        }
    }
    return ansIndex * 4;
}

void evaluateExpression(int length) {
    int sum = 0;
    for (int i = 0; i < length / 4; i++) {
        int decimal = 0;
        for (int j = 0; j < 4; j++) {
            decimal = (decimal << 1) | twoAnswer[4 * i + j];
        }
        sum += operatorSymbol[i] * decimal;
    }

    printf("%d\n", sum);
}
