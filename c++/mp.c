#include <stdio.h>

int mySum(int x, int y) {
    return x + y;
}

int main() {
    int (*func)(int x, int y);
    func = mySum;
    printf("%d", func(2, 3));
}