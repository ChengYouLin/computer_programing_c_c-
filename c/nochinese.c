#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "math.h"
#include <ctype.h>
#include <stdio.h>

# define sixteenArray 17

int i = 0; 
int j = 0; 
int k = 0; 
int a = 0; 

char expression[50];  
char inputValue[50];
int operatorSymbol[50];

int answer[50]; 

int twoAnswer[100]; 

char sixteenNumber[sixteenArray]= {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                                    'A', 'B', 'C', 'D', 'E', 'F'};
char twoNumber[sixteenArray][5] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                                   "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};
int number[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

void dealWith();

void functionOperate();

int two2Ten(int length, int index);

int main() {
    
    scanf("%s", expression);

    
    while (expression[i] != '\0') {
        
        
        if(expression[0] == '-'){
            operatorSymbol[j] = -1;
            j++;
            i++;
        }else {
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
        }else if ((expression[i] == '+' || expression[i] == '-' ) && i != 0){
            if(expression[i] == '+'){
                operatorSymbol[j] = 1;
            }else{
                operatorSymbol[j] = -1;
            }
            i++;
            j++;
            inputValue[k] = '/';
        }else if (expression[i] == 'f') {
            inputValue[k] = expression[i]; 
            k++;
            i += 2;  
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

    i = 0; 
    k = 0; 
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
            
                i += 4;
                k++;
                length += 4;
            }


            printf("%d\n", twoAnswer[0]);
            printf("%d\n", twoAnswer[1]);
            printf("%d\n", twoAnswer[2]);
            printf("%d\n", twoAnswer[3]);
 
            answer[a] = two2Ten(length-1, 0);
            a++;
            k++;
        }
    }

    
    int answerSum = 0;
    for(int l = 0; l < a; l++){
        printf("%s", "here2 OK!\n");
        answerSum = operatorSymbol[l] * answer[l] + answerSum;
    }
    printf("%d\n", answerSum);

}


void dealWith(){


    i += 2;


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
                
                dealWith();
            }
        }
    inputValue[k] = '/';
    }
}


void functionOperate(){
    k += 2; 
    int sum = 0;
    while (inputValue[k] != '/'){ 
        if(isdigit(inputValue[k])){
            sum = inputValue[k] - '0' + sum;
            k++;
        }else{
            sum = inputValue[k] - 'A' + 10;
            k++;
        }
    }
    answer[a] = sum;
    a++;
    k++; 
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

