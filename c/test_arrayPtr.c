#include <stdio.h>
#define SIZE 5

int main(){
	int a[SIZE];
	for(int i = 0; i < SIZE; i++){
		scanf("%d", &a[i]);
	}

	int *ptr = a;
	ptr = &(a[2]);
	for(int i = 0; i < 2; i++){
		ptr[i] += 3;
	}

	for(int i = 0; i < SIZE; i++ ){
		printf("a[%d] = %d\n", i, a[i]);
	}

}
