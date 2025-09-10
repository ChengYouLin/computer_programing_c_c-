#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "math.h"
#include <ctype.h>
#include <stdio.h>

#define sixteenArray 17

int i = 0;
int j = 0;
int k = 0;
int a = 0;
int length = 0;

int answerSum = 0;

char expression[50];
char inputValue[50];
int operatorSymbol[50];

int answer[50];

int twoAnswer[100];

char sixteenNumber[sixteenArray] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                                      'A', 'B', 'C', 'D', 'E', 'F'};
char twoNumber[sixteenArray][5] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                                     "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};

void dealWith();

void functionOperate();

int two2Ten(int length, int index);

void sum2two(int num);

void two2Sixteen();

int answerChar[10000];
int charAnswer[10000];
int answerIndex = 0;

int main() {
    scanf("%s", expression);

    while (expression[i] != '\0') {
        if (expression[i] == 45 && i == 0) {
            operatorSymbol[j] = -1;
            j++;
            i++;
        } else if (i == 0) {
            operatorSymbol[j] = 1;
            j++;
        }

        if (isdigit(expression[i])) {
            inputValue[k] = expression[i] - '0';
            i++;
            k++;
        } else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F') {
            inputValue[k] = expression[i];
            i++;
            k++;
        } else if ((expression[i] == 43 || expression[i] == 45) && i != 0) {
            if (expression[i] == 43) {
                operatorSymbol[j] = 1;
            } else {
                operatorSymbol[j] = (-1);
            }
            i++;
            j++;
            inputValue[k] = '/';
            k++;
        } else if (expression[i] == 'f') {
            inputValue[k] = expression[i];
            k++;
            i += 2;
            while (expression[i] != ')') {
                if (isdigit(expression[i])) {
                    inputValue[k] = expression[i] - '0';
                    k++;
                } else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F') {
                    inputValue[k] = expression[i];
                    k++;
                }
                i++;
            }
            i++;
            inputValue[k] = '/';
        } else if (expression[i] == '(') {
            i++;
            dealWith();
        }
    }
    inputValue[k] = '/';

    i = 0;
    k = 0;

    while (inputValue[k] != '\0') {
        if (inputValue[k] == 'f') {
            functionOperate();
        } else {
            int length = 0;
            while (inputValue[k] != '/') {
                if (inputValue[k] == 'A' || inputValue[k] == 'B' || inputValue[k] == 'C' || inputValue[k] == 'D' || inputValue[k] == 'E' || inputValue[k] == 'F') {
                    int index = inputValue[k] - 'A' + 10;
                    twoAnswer[i] = (twoNumber[index][0] - '0');
                    twoAnswer[i + 1] = (twoNumber[index][1] - '0');
                    twoAnswer[i + 2] = (twoNumber[index][2] - '0');
                    twoAnswer[i + 3] = (twoNumber[index][3] - '0');
                } else {
                    int index = inputValue[k] - '0';
                    index = index + 48;
                    twoAnswer[i] = (twoNumber[index][0] - '0');
                    twoAnswer[i + 1] = (twoNumber[index][1] - '0');
                    twoAnswer[i + 2] = (twoNumber[index][2] - '0');
                    twoAnswer[i + 3] = (twoNumber[index][3] - '0');
                }
                i += 4;
                k++;
                length += 4;
            }
            answer[a] = two2Ten(length - 1, 0);
            a++;
            k++;
        }
    }

    answerSum = 0;
    for (int l = 0; l < a; l++) {
        answerSum = operatorSymbol[l] * answer[l] + answerSum;
    }
    printf("%d\n", answerSum);

    int answerOper = 1;

    if (answerSum < 0) {
        answerOper = 0;
        answerSum = answerSum * -1;
        printf("-0x");
    } else {
        printf("0x");
    }

    sum2two(answerSum);

    int correctOrder = 0;

    for (int i = length - 1; i >= 0; i--) {
        charAnswer[correctOrder] = answerChar[(i)];
        correctOrder++;
    }
    charAnswer[correctOrder] = '\0';

    int check = length % 4;
    char trueAnswerChar[10000];

    if (check == 3) {
        check = 1;
    } else if (check == 1) {
        check = 3;
    }

    if (check != 0) {
        length = (length / 4) * 4 + 4;
        for (int i = 0; i < check; i++) {
            trueAnswerChar[i] = 0;
        }
        int k = 0;
        for (int j = check; j < length; j++) {
            trueAnswerChar[j] = charAnswer[k];
            k++;
        }
    } else {
        length = (length / 4) * 4;
        for (int i = 0; i < length; i++) {
            trueAnswerChar[i] = charAnswer[i];
        }
    }

    for (int i = 0; i < length; i += 4) {
        for (int j = 0; j < 16; j++) {
            if (trueAnswerChar[i] == (twoNumber[j][0] - '0') &&
                trueAnswerChar[i + 1] == (twoNumber[j][1] - '0') &&
                trueAnswerChar[i + 2] == (twoNumber[j][2] - '0') &&
                trueAnswerChar[i + 3] == (twoNumber[j][3] - '0')) {
                printf("%c", sixteenNumber[j]);
                break;
            }
        }
    }
}

void dealWith() {
    if (expression[i] == '(') {
        dealWith();
    } else {
        while (expression[i] != ')') {
            if (isdigit(expression[i])) {
                inputValue[k] = expression[i] - '0';
                i++;
                k++;
            } else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F') {
                inputValue[k] = expression[i];
                i++;
                k++;
            } else if ((expression[i] == '+' || expression[i] == '-') && i != 0) {
                if (operatorSymbol[j - 1] == '-') {
                    if (expression[i] == '+') {
                        operatorSymbol[j] = -1;
                    } else {
                        operatorSymbol[j] = 1;
                    }
                } else {
                    if (expression[i] == '+') {
                        operatorSymbol[j] = 1;
                    } else {
                        operatorSymbol[j] = -1;
                    }
                }
                i++;
                j++;
                inputValue[k] = '/';
            } else if (expression[i] == '(') {
                i++;
                dealWith();
            }
        }
        inputValue[k] = '/';
    }
}

void functionOperate() {
    k++;
    int sum = 0;
    while (inputValue[k] != '/') {
        if (inputValue[k] == 'A' || inputValue[k] == 'B' || inputValue[k] == 'C' || inputValue[k] == 'D' || inputValue[k] == 'E' || inputValue[k] == 'F') {
            sum = inputValue[k] - 'A' + 10;
            k++;
        } else {
            sum = inputValue[k] - '0' + 48 + sum;
            k++;
        }
    }
    answer[a] = sum;
    a++;
    k++;



    //錯誤
        k ++;  // 跳過 "f"(確認值)
    int sum = 0;
    int k2 = k;

    while (inputValue[k] != '/'){ 
        length++;
        k++;
    }
    int power = length - 1;
    for(int i = k2; i < length + k2; i++){
        sum = (inputValue[i] - '0' + 48 ) * pow (10 , power) + sum;
        power--;
    }
    printf("%d\n", sum);
    length = 0;
    sum2two(sum);


    int correctOrder = 0;


    for(int i = length - 1 ; i >= 0 ; i--){
        charAnswer[correctOrder] = answerChar[(i)];
        correctOrder++;
    }

    charAnswer[correctOrder] = '\0';

    int check = length % 4;
    char trueAnswerChar[10000];
    
    if (check == 3){
        check = 1;
    }else if(check == 1){
        check = 3;
    }

    if(check != 0){
        length = (length/4) *4 + 4;
        for (int i = 0 ; i < check; i++){
            trueAnswerChar[i] = 0;
        }
        int k = 0;
        for(int j = check; j < length; j++){
            trueAnswerChar[j] = charAnswer[k];
            k++;
        }
    }else{
        length = (length/4) *4;
        for (int i = 0 ; i < length; i++){
            trueAnswerChar[i] = charAnswer[i];
        }
    }

    int sixtennSum = 0;


    for( int i = 0 ; i < length ; i+=4){
        for(int j = 0 ; j < 16 ; j++){
            if( trueAnswerChar[i] == (twoNumber[j][0] - '0')&&
                trueAnswerChar[i+1] == (twoNumber[j][1] - '0')&&
                trueAnswerChar[i+2] == (twoNumber[j][2] - '0') &&
                trueAnswerChar[i+3] == (twoNumber[j][3] - '0')){
                sixtennSum = j + sixtennSum;
                    break;
                }  
        }
    }
    printf("%d\n", sixtennSum);
    answer[a] = sixtennSum;
    a++;
    length = 0;
    k++;
}

int two2Ten(int length, int index) {
    if (length == index) {
        if (twoAnswer[index] == 0) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (twoAnswer[index] == 1) {
            return (pow(2, length - index) + two2Ten(length, (index + 1)));
        } else {
            return (0 + two2Ten(length, index + 1));
        }
    }
}

void sum2two(int num) {
    if (num == 0) {
        answerChar[length] = '\0';
    } else {
        answerChar[length] = num % 2;
        length++;
        sum2two(num / 2);
    }
}
