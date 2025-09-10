# include "stdio.h"
# include "stdlib.h"
# include "string.h"
# include "math.h"
# include "ctype.h"
#include <ctype.h>

int main(){
    
    char x = 'a';
    char y = 'b';
    char z = 'c';

    int result;

    // 是不是字母或數字
    result = isalnum(x);
    printf("x = %d\n", result);  // 1

    // 是不是字母
    result = isalpha(x);

    // 是不是大寫或小寫
    result = islower(x);
    result = isupper(x);

    // 是不是數字
    result = isdigit(x);

    // 是不是十六進位
    result = isxdigit(x);

    // 是不是可顯示字元
    result = isprint(x);

    // 是不是可顯示字元，不含空白
    result = isgraph(x);

    // 是不是空白
    result = isspace(x);

    // 是不是控制字元
    // 例如：換行、tab、退格、空格、換頁、回車
    result = iscntrl(x);

    // 是不是標點符號
    // 例如：逗號、句號、問號、驚嘆號
    result = ispunct(x);

    //////////////////////////

    // 轉換大小寫
    // 不是字母則不會轉換
    char resultChar;
    resultChar = tolower(x);
    resultChar = toupper(x);


    //////////////////////////

    // EOF
    // End Of File
    // 代表檔案結束
    // 通常是 -1
    while((result = getchar()) != EOF){
        putchar(result);
    }

    //////////////////////////

    // string種類
    char strEX[] = "Hello"; // 會自動加上 \0 ；可以調整個別單字

    char *strEX2 = "World"; // 會自動加上 \0 ；不可以調整個別單字
    // 上面這個屬於唯獨 string pool

    //////////////////////////

    // string 操作

    // 字串長度 strlen
    // 不含 \0
    result = strlen(strEX); // 5


    // 字串複製 strcpy , strncpy
    char str1[20] = "Hello";
    char str2[20] = "World";

    char *resultStr;

    strcpy(str1, str2);
    printf("str1 = %s\n", str1); // World

    strncpy(str1, str2, 3);
    printf("str1 = %s\n", str1); // Wor


    // 先復原範例
    strcpy(str1, "Hello");
    strcpy(str2, "World");


    // 字串連接 strcat, strncat
    // 第二個字串會接在第一個字串後面
    strcat(str1, str2);
    printf("str1 = %s\n", str1); // HelloWorld

    // 限制第二個字串長度，特定長度內的字串會接在第一個字串後面
    strncat(str1, str2, 3);
    printf("str1 = %s\n", str1); // HelloWorldWor


    // 先復原範例
    strcpy(str1, "Hello");
    strcpy(str2, "World");

    
    // 字串比較 strcmp, strncmp
    // 比較兩個字串是否相同
    result = strcmp(str1, str2);
    printf("result = %d\n", result); // -1
    // 第一個 減去 第二個 = 如果第一個小第二個大，則呈現負號

    // 限制比較長度
    result = strncmp(str1, str2, 3);

    //////////////////////////

    // 字串搜尋 strchr, strrchr
    // 找尋特定字元
    // strchr 由左至右找尋
    // strrchr 由右至左找尋
    // 回傳指標
    resultStr = strchr(str1, 'l');
    printf("resultStr = %s\n", resultStr); // llo

    resultStr = strrchr(str1, 'l');
    printf("resultStr = %s\n", resultStr); // lo



    //////////////////////////

    // 字串搜尋 strstr
    // 找尋特定字串後所有東西都會回傳
    // 找不到則回傳 NULL
    // 回傳指標
    resultStr = strstr(str1, "lo");
    printf("resultStr = %s\n", resultStr); // lo

    resultStr = strstr(str1, "lo1");
    printf("resultStr = %s\n", resultStr); // NULL

    //////////////////////////

    // strspn
    // 回傳指標 相同的位置第一個字元
    char str3[] = "ll";
    result = strspn(str1, str3);
    printf("result = %d\n", result); // 2


    // strcspn
    // 出現在第幾個字元
    result = strcspn(str1, str3);
    printf("result = %d\n", result); // 0


    //////////////////////////

    // 字串分割 strtok
    char str4[] = "Hello World";
    char *token;
    token = strtok(str4, " ");
    while(token != NULL){
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }



}