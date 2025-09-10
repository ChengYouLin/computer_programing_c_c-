#include "stdio.h"
#include "stdlib.h"
#include <ctype.h>
#include <stdio.h>

# define sixteenArray 17

int i = 0; // 輸入值的index
int j = 0; // 運算符號的index
int k = 0; // 輸入值（已拆解成數字和斜線）的index

char expression[10000000000];  // 假設最大輸入長度為 100000
char inputValue[10000000000];
int operatorSymbol[10000000000];


char sixteenNumber[sixteenArray]= {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                                    'A', 'B', 'C', 'D', 'E', 'F'};
char twoNumber[sixteenArray][5] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                                   "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};


int main() {

    scanf("%s", expression);


    while (expression[i] != '\0') {
        if(expression[0] == '-'){
            operatorSymbol[j] = -1;
            j++;
        }else{
            operatorSymbol[j] = 1;
            j++;
        }

        if(isdigit(expression[i])){
            inputValue[k] = expression[i] - '0';
            i++;
            k++;
        }else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F'){
            inputValue[k] = expression[i];
            i++;
            k++;
        }else if ((expression[i] == '+' || expression[i] == '-' ) && i != 0){
            if(expression[i] == '+'){
                operatorSymbol[j] = 1;
            }else{
                operatorSymbol[j] = -1;
            }
            i++;
            j++;
        }else if (expression[i] == 'f') {  // 當前字符是函數 f
            i += 2;  // 跳過 "f("
            inputValue[j] = expression[i];
            j++;
            while(expression[i] != ')'){
                if(isdigit(expression[i])){
                    inputValue[j] = expression[i] - '0';
                    j++;
                }else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F'){
                    inputValue[j] = expression[i];
                    j++;
                }
                i++;
            }
            i++;  // 跳過 ")"
        } else {
            i++;  // 跳過其他(, );
        }
        inputValue[k] = '/';
    }

    i = 0;
    k = 0;
    int tenAnswer[1000000];
    char twoAnswer[1000000];

    while (inputValue[k] != '\0') {

        while (inputValue[k] != '/'){
            int length = 0;
            if(inputValue[k] == 'f'){
                // 處理函數運算
                //在這裡面要做完！！不然會跑去下面轉成二進位
            }else{
                // 16轉2
                twoAnswer[i] = twoNumber[sixteenNumber[inputValue[k]]][0];
                twoAnswer[i+1] = twoNumber[sixteenNumber[inputValue[k]]][1];
                twoAnswer[i+2] = twoNumber[sixteenNumber[inputValue[k]]][2];
                twoAnswer[i+3] = twoNumber[sixteenNumber[inputValue[k]]][3];
                i += 4;
                k++;
                length++;
            }
            
        }
        k++;
    }
    
}


// 處理包超多的括號
void dealWith(){

    // 進入方程式後 把i + 1
    // 進來前不要加一
    i++;

    // 如果進入方程式的下一個，還是括號，就再呼叫一次
    // 如果不是括號，就進入運算直到遇到括號結束
    if(expression[i] == '('){
        dealWith();
    }else{
        while(expression[i] != ')'){
            if(isdigit(expression[i])){
                inputValue[k] = expression[i] - '0';
                i++;
                k++;
            }else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F'){
                inputValue[k] = expression[i];
                i++;
                k++;
            }else if ((expression[i] == '+' || expression[i] == '-' ) && i != 0){
                if(expression[i] == '+'){
                    operatorSymbol[j] = 1;
                }else{
                    operatorSymbol[j] = -1;
                }
                i++;
                j++;
                inputValue[k] = '/';
            }else if(expression[i] == '('){
                // 避免在括號內運算子後又遇到括號！！！！！
                dealWith();
            }
        }
    //括號結束，把最後一組數字用斜線隔開存入
    inputValue[k] = '/';
    }
}

// 處理函數運算
void functionOperate(){
    
    // 因為會是碰到f 才進來，所以i會是f的下一個
    i++;
}

//
