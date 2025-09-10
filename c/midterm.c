#include <stdio.h>

int re (int n, int a){
    printf("%d\n", a);
    if (n == 0){
        return a;
    }else if ( n % 2 == 0){
        return re(n-1, ++a * 3);
    }else{
        return re(n-1, a++ * 5);
    }    
}

int main(){
    printf("%d\n", re(7, 1));
    return 0;
}