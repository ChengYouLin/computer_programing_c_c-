#include "stdio.h"

int Letter2int(char c){
	int list[26] = {1, 0, 9, 8, 7, 6, 5, 4, 9, 3, 2, 2, 1, 0, 8, 9, 8, 7, 6, 5, 4, 3, 1, 3, 2, 0};
	return(list[c-'A']);
}

int main() {
	
	int times;
	scanf("%d", &times);

	char Letter[times];
	int a[times], b[times], c[times], d[times], e[times], f[times], g[times], h[times], k[times];

    for (int i = 0; i < times; i++ ){
        scanf(" %c %1d %1d %1d %1d %1d %1d %1d %1d %1d", &Letter[i], 
               &a[i], &b[i], &c[i], &d[i], &e[i], &f[i], &g[i], &h[i], &k[i]);
    }


	for (int i = 0; i < times; i++){
		int checksum = 0;
		checksum += Letter2int(Letter[i]);

		checksum = checksum + a[i] * 8 + b[i] * 7 + c[i] * 6 + d[i] * 5 + e[i] * 4 + f[i] * 3 + g[i] * 2 + h[i] * 1 + k[i] * 1;

		if( a[i] == 1 || a[i] == 2 ){
			if ( checksum % 10 == 0 ){
				printf("Valid\n");
			}else{
				printf("Invalid\n");
			}
		}else{
			printf("Invalid\n");
		}

	}

}
