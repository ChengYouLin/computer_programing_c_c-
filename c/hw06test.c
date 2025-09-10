#include <stdio.h>
#include <stdlib.h>
#define LL long long

int counts[3] = {0, 0, 0}; // 各袋子的使用次數

// bag0
LL f1(LL x) {
    return x * (++counts[0]) * 2;
}

// bag1
LL f2(LL x) {
    return x * (++counts[1]) * 3;
}

// bag2
LL f3(LL x) {
    return x * (++counts[2]) * 5;
}

// qsort 比較函式
int compare(const void *a, const void *b) {
    LL diff = (*(LL*)a - *(LL*)b);
    return (diff > 0) - (diff < 0); // 正數傳回1，負數傳回-1
}

int main() {
    LL (*f[3])(LL) = {f1, f2, f3};
    
    int n;
    scanf("%d", &n);

    LL result[500000];

    for (int i = 0; i < n; i++) {
        int bag;
        LL x;
        scanf("%d %lld", &bag, &x);
        result[i] = f[bag](x);
    }

    qsort(result, n, sizeof(LL), compare); // 排序

    for (int i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        printf("%lld", result[i]);
    }
    printf("\n");

    return 0;
}
