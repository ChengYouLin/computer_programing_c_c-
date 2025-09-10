#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "math.h"
#include <ctype.h>
#include <stdio.h>

# define sixteenArray 17

int i = 0; // 輸入值的index
int j = 0; // 運算符號的index
int k = 0; // 輸入值（已拆解成數字和斜線）的index
int a = 0; // answer的index
int length = 0; // 用來計算二進位的長度

int answerSum = 0;

char expression[50];  // 假設最大輸入長度為 100000
char inputValue[50];
int operatorSymbol[50];

int answer[50]; // 存入轉成十進位的數字

int twoAnswer[100]; // 把十六進位轉二進位存入

char sixteenNumber[sixteenArray]= {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                                    'A', 'B', 'C', 'D', 'E', 'F'};
char twoNumber[sixteenArray][5] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                                   "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};
int number[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

void dealWith();

void functionOperate();

int two2Ten(int length, int index);

void sum2two(int num);

void two2Sixteen();

int answerChar[10000];
int charAnswer[10000];
char answerSixteenChar[10000];
int answerIndex = 0;

int main() {
    
    scanf("%s", expression);

    // 整理輸入的內容
    while (expression[i] != '\0') {
        
        //處理第一個值可能是負號
        if(expression[i] == 45 && i == 0){
            operatorSymbol[j] = -1;
            j++;
            i++;
        }else if ( i == 0){
            operatorSymbol[j] = 1;
            j++;
        }

        if(isdigit(expression[i])){
            inputValue[k] = expression[i] - '0';
            i++;
            k++;
        }else if(expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F'){
            inputValue[k] = expression[i];
            i++;
            k++;
        }else if ((expression[i] == 43 || expression[i] == 45 ) && i != 0){
            // 43是+號 45是-號
            if(expression[i] == 43){    
                operatorSymbol[j] = 1;
            }else{
                operatorSymbol[j] = (-1);
            }
            i++;
            j++;
            inputValue[k] = '/';
            k++;
        }else if (expression[i] == 'f') {
            inputValue[k] = expression[i]; //把f存入
            k++;
            i += 2;  // 跳過 "f("
            while(expression[i] != ')'){
                if(isdigit(expression[i])){
                    inputValue[k] = expression[i] - '0';
                    k++;
                }else if (expression[i] == 'A' || expression[i] == 'B' || expression[i] == 'C' || expression[i] == 'D' || expression[i] == 'E' || expression[i] == 'F'){
                    inputValue[k] = expression[i];
                    k++;
                }
                i++;
            }
            i++; 
            inputValue[k] = '/';
        }else if (expression[i] == '('){
            dealWith();
            i++;
        }
    }
    inputValue[k] = '/';

    i = 0; // 改用在二次轉換時使用
    k = 0; // 一樣用在inputValue的index

    while (inputValue[k] != '\0') {
        
        if(inputValue[k] == 'f'){
            functionOperate();
        }else{
            int length = 0;
            while (inputValue[k] != '/'){

                if(inputValue[k] == 'A' || inputValue[k] == 'B' || inputValue[k] == 'C' || inputValue[k] == 'D' || inputValue[k] == 'E' || inputValue[k] == 'F'){
                    int index = inputValue[k] - 'A' + 10;
                    twoAnswer[i] = (twoNumber[index][0] - '0');
                    twoAnswer[i+1] = (twoNumber[index][1] - '0');
                    twoAnswer[i+2] = (twoNumber[index][2] - '0');
                    twoAnswer[i+3] = (twoNumber[index][3] - '0');
                }else{
                    int index = inputValue[k] - '0';
                    index = index + 48;
                    twoAnswer[i] = (twoNumber[index][0] - '0') ;
                    twoAnswer[i+1] = (twoNumber[index][1] - '0');
                    twoAnswer[i+2] = (twoNumber[index][2] - '0');
                    twoAnswer[i+3] = (twoNumber[index][3] - '0');
                }
                // 16轉2
                i += 4;
                k++;
                length += 4;
            }
            answer[a] = two2Ten(length-1, 0);
            a++;
            k++;
        }
    }

    // 加總
    answerSum = 0;
    for(int l = 0; l < a; l++){
        answerSum = operatorSymbol[l] * answer[l] + answerSum;
    }
    printf("%d\n", answerSum);
     
    int answerOper = 1;

    if(answerSum < 0){
        answerOper = 0;
        answerSum = answerSum * -1;
    }

    sum2two(answerSum);
    

    int correctOrder = 0;


    for(int i = length - 1 ; i >= 0 ; i--){
        charAnswer[correctOrder] = answerChar[(i)];
        correctOrder++;
    }

    
    two2Sixteen();


    //用迴圈和answrindex
    if(answerOper == 0){
        printf("-0x");
        for(int i = 0 ; i <= answerIndex; i++){
            printf("%c", answerSixteenChar[i]);
        }
    }else if(answerOper == 1){
        printf("0x");
        printf("%s", answerSixteenChar);
    }

}

// 處理包超多的括號
void dealWith(){

    // 進入方程式後 把i + 1 跳過f
    // 再加一 跳過第一個括號
    // 進來前不要加一
    i += 2;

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
                // 確認括號外的運算子
                if(operatorSymbol[j-1] == '-'){
                    if(expression[i] == '+'){
                        operatorSymbol[j] = -1;
                    }else{
                        operatorSymbol[j] = 1;
                    }
                }else{
                    if(expression[i] == '+'){
                        operatorSymbol[j] = 1;
                    }else{
                        operatorSymbol[j] = -1;
                    }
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

// 處理函數運算完，要記得跳過斜線，回到主程式才有辦法繼續往下判斷
void functionOperate(){
    k ++;  // 跳過 "f"(確認值)
    int sum = 0;
    while (inputValue[k] != '/'){ 
        
        if(inputValue[k] == 'A' || inputValue[k] == 'B' || inputValue[k] == 'C' || inputValue[k] == 'D' || inputValue[k] == 'E' || inputValue[k] == 'F'){
            sum = inputValue[k] - 'A' + 10;
            k++;
        }else{
            sum = inputValue[k] - '0' + 48 + sum;
            printf("%d\n",inputValue[k] - '0' + 48) ;
            k++;
        }

    }
    answer[a] = sum;
    a++;
    k++; // 跳過 "/"
}

int two2Ten(int length, int index){

    if(length == index){
        if (twoAnswer[index] == 0){
            return 0;
        }else{
            return 1;
        }
    }else{
        if(twoAnswer[index] == 1){
            return(pow(2, length - index) + two2Ten(length, (index + 1)));
        }else{
            return (0 + two2Ten(length, index + 1));
        }
    }
}


void sum2two(int num){
    if(num == 0){

    }else{
        answerChar[length] = num % 2;
        length++;
        sum2two(num / 2);
    }

}



void two2Sixteen(){
printf("%d", length);
    int check = length % 4;
    char trueAnswerChar[10000];
    if (check == 3){
        check = 1;
    }else if(check == 1){
        check = 3;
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
    printf("%d", length);
    for(int i = 0 ; i < length ; i++){
        printf("%d", trueAnswerChar[i]);
    }

    for( int i = 0 ; i < length ; i+=4){
        for(int j = 0 ; j < 16 ; j++){
            if( trueAnswerChar[i] == (twoNumber[j][0] - '0')&&
                trueAnswerChar[i+1] == (twoNumber[j][1] - '0')&&
                trueAnswerChar[i+2] == (twoNumber[j][2] - '0') &&
                trueAnswerChar[i+3] == (twoNumber[j][3] - '0')){
                    answerSixteenChar[answerIndex] = sixteenNumber[j];
                    answerIndex++;
                    break;
                }
            }

    }
    answerSixteenChar[answerIndex] = '\0';
}
}