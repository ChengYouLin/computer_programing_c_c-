# include "stdio.h"
# include "stdlib.h"
# include "string.h"
# include "math.h"
# include "ctype.h"

int main(){
    
    // fopen
    // r 讀取
    // w 寫入
    // a 附加
    // r+ 讀取和寫入
    // w+ 讀取和寫入（檔案不存在則建立）
    // a+ 讀取和附加
    // rb 讀取二進位
    // wb 寫入二進位
    // ab 附加二進位
    // rb+ 讀取和寫入二進位
    // wb+ 讀取和寫入二進位（檔案不存在則建立）
    // ab+ 讀取和附加二進位

    // 第一步 FILE *fp
    // 第二步 fp = fopen("檔案名稱", "模式")
    // 第三步 fclose(fp)
    FILE *file = fopen("test.txt", "w");
    if(file == NULL){
        printf("檔案開啟失敗\n");
        return 1;
    }

    // fgetc
    // fputc
    fgetc(file);
    fputc('a', file);

    // fgets
    fgets("test", 5, file);
    // 講檔案讀取一行放到字串中（包含換行符號）
    // fgets(字串, 字串長度, 檔案指標)
    // stdin可以讀取鍵盤輸入

    // fputs
    fputs("test", file);
    // 將字串寫入檔案
    // 用stdout可以將字串寫入螢幕
    // puts(自動換行)
    puts("test");


}