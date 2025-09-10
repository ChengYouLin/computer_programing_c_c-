#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char expression[100];  // 假設最大輸入長度為 100
    int values[10];        // 假設最多有 10 個數值
    int valueIndex = 0;
    int i = 0, num = 0;

    // 接收使用者輸入
    printf("請輸入表達式：");
    scanf("%s", expression);

    while (expression[i] != '\0') {
        if (isdigit(expression[i])) {  // 當前字符是數字
            num = 0;
            while (isdigit(expression[i])) {
                num = num * 10 + (expression[i] - '0');  // 將字符轉為數字
                i++;
            }
            values[valueIndex++] = num;  // 將數字存入 values 陣列
        } else if (expression[i] == 'f') {  // 當前字符是函數 f
            i += 2;  // 跳過 "f("
            num = 0;
            while (isdigit(expression[i])) {
                num = num * 10 + (expression[i] - '0');  // 解析 f 內的數字
                i++;
            }
            values[valueIndex++] = num;  // 將函數內的數字存入 values 陣列
            i++;  // 跳過 ")"
        } else {
            i++;  // 跳過其他字符（如 +, -, (, ) 等）
        }
    }

    // 印出結果
    printf("解析結果:\n");
    printf("共有 %d 個數值：", valueIndex);
    printf("\n");
    
    printf("%d\n", values[0]);

    for (int j = 0; j < valueIndex; j++) {
        printf("%d ", values[j]);
    }
    printf("\n");


    char test[10];
    test[0] = '1';
    test[1] = '2';
    int p = 0;
    while (test[p]!='\0') {
        printf("%d\n", test[p]);
        p++;
    }

    char str[5] = {'1', '2', '3', '4'};
    char arr[100];


    char a = str[0];
    char b = str[1];
    char c = str[2];
    char d = str[3];

    strcat(arr, &a);
    strcat(arr, &b);
    strcat(arr, &c);
    strcat(arr, &d);

    printf("%s\n", arr);




    printf("%s\n", arr);

    return 0;
}
