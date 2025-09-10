#include "stdio.h"
#include <stdio.h>

int a=2, b=3, c=6;

void foo_1(int b){
    int a = 0;
    --a;
    b/=2;
    c--;
    printf("%d %d %d\n", a, b, c);
}

void foo_2(){
    static int c = 0;
    a++;
    b = b*2;
    printf("%d %d %d\n", a, b, ++c);
}

int foo_3(int a){
    a-=a;
    b+=b;
    c*=c;
    return c++;
}

int main(){

    printf("%d %d %d\n", a, b, c);
    foo_1(b++);
    foo_2();
    b = foo_3(a);
    foo_2();
    foo_1(--a);
    printf("%d %d %d\n", a, b, c);
}