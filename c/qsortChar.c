#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 比較函式，用於排序字串（字典序）
int compareStrings(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

int main() {
    const char *arr[] = {"banana", "apple", "cherry", "date"};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }

    // 使用 qsort 排序
    qsort(arr, n, sizeof(char *), compareStrings);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }

    return 0;
}
