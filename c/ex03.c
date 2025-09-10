#include "stdio.h"


int main(){}
int dayLeft, priceTicket;
scanf("%d %d", &dayLeft, priceTicket);

int max = 0;
int price[dayLeft];
int profit = 0;

for( int i = 0, i < dayLeft, i++){
    scanf("%d", &price[dayLeft];
}

for( int i = 0, i < dayLeft, i++){
    int firstOne = price[i];

    for ( int j = 1 , i + j < dayLeft, j++){
        int nextOne = price[i+j];
        if (profit < (nextOne-firstOne)){
            prifit = nextOne-firstOne;
        }
    }
}

if(profit > priceTicket){
    printf("1");
}else{
    printf("0");
}
}