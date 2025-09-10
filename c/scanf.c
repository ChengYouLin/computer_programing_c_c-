# include "stdio.h"
# include "stdlib.h"
# include "string.h"
# include "math.h"
# include "ctype.h"

int main(){

    int day, month, year;
    scanf("%d/%d/%d", &day, &month, &year);

    // scanf 用法 碰到空格或換行就會停止
    // 如果裡面字串放入非空白字元，就必須再輸入資料時找到相同字元！
    // 輸入： 12/12/2012
    // 分別接收到 12, 12, 2012

    //////////////////////////

    int i = 5;
    int *iptr = &i;
    // & 取得他的地址
    // * 取得他的值

    printf("i = %d\n", i); // 5
    printf("iptr = %d\n", *iptr); // 5

    //////////////////////////

    int arr[5] = {1, 2, 3, 4, 5};
    int *ptr = arr;

    ptr = &arr[2]; // 讓指標從array的第三個位置開始指向

    for(int i = 0; i < 3; i++){
        printf("%d\n", *ptr); // 3, 4, 5
        ptr++;
    }

    //////////////////////////

    int (*arrPtr)[5]; // 指向一個有5個元素的陣列
    int *arrPtr2[5];  // 有5個指標的陣列

    //////////////////////////


}
