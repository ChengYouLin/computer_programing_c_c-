#include <stdio.h>
#include <string.h>
#include <ctype.h> // 包含 tolower 函數
#define MAX_LINES 9
#define MAX_LENGTH 100

int main() {
    char lines[MAX_LINES][MAX_LENGTH]; // 用於存儲每行輸入
    int i;

    // 讀取 9 行輸入
    for (i = 0; i < MAX_LINES; i++) {
        fgets(lines[i], MAX_LENGTH, stdin);

        // 移除結尾的換行符號（如果有）
        size_t len = strlen(lines[i]);
        if (len > 0 && lines[i][len - 1] == '\n') {
            lines[i][len - 1] = '\0';
        }
    }

    // 倒序輸出，每行轉換為小寫後再輸出
    for (i = MAX_LINES - 1; i >= 0; i--) {
        for (int j = 0; lines[i][j] != '\0'; j++) {
            lines[i][j] = tolower((unsigned char)lines[i][j]); // 將每個字元轉為小寫
        }
        printf("%s\n", lines[i]); // 輸出已轉換的小寫字串
    }

    return 0;
}
