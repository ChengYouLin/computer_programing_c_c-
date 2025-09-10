#include <stdio.h>
#include <stdlib.h>
#define LL long long
#define inf 1000000000

void bubbleSort( LL * const array, const int size );

// bag0
LL f1(LL x) {
    static int count = 0;
    count++;
    return x * count * 2;
}

// bag1
LL f2(LL x) {
    static int count = 0;
    count++;
    return x * count * 3;
}

// bag2
LL f3(LL x) {
    static int count = 0;
    count++;
    return x * count * 5;
}

int main() {

    LL (*f[3])(LL) = {f1, f2, f3};

    int times;
    int index = 0;
    scanf("%d", &times);

    LL result[times];

    while(times!=0) {
        
        LL x;
        LL *ptr = &x;

        int bag;
        scanf("%d %lld", &bag, &x);

        result[index] = f[bag](*ptr);
        index++;

        //printf("f[%d](%lld) = %lld\n", bag, x, f[bag](*ptr));

        times--;
    }

    bubbleSort(result, index+1);  

    
    for(int i = 0; i < index - 1; i++) {
        printf("%lld ", result[i]);
    }
    printf("%lld", result[index - 1]);
    
    return 0;
}

void bubbleSort( LL * const array, const int size )
{
    void swap( LL *element1Ptr, LL *element2Ptr ); /* prototype */
    int pass; /* pass counter */
    int j; /* comparison counter */

    /* loop to control passes */
    for ( pass = 0; pass < size - 1; pass++ ) {

        /* loop to control comparisons during each pass */
        for ( j = 0; j < size - 1; j++ ) {

            /* swap adjacent elements if they are out of order */
            if ( array[ j ] > array[ j + 1 ] ) {
                swap( &array[ j ], &array[ j + 1 ] );
            } /* end if */
        } /* end inner for */
    } /* end outer for */
} /* end function bubbleSort */

/* swap values at memory locations to which element1Ptr and
   element2Ptr point */
void swap( LL *element1Ptr, LL *element2Ptr )
{
    LL hold = *element1Ptr;
    *element1Ptr = *element2Ptr;
    *element2Ptr = hold;
} /* end function swap */