#include <stdio.h>
#include "calc.h"
int bigger_than_10(double x) {
    return x > 10;  
}

int main() {
    double arr[] = {5.2, 11.0, 7.3, 25.8, 10.0, 18.2};
    int n = 6;

    int count = COUNTIF(arr, n, bigger_than_10);

    printf("大于 10 的元素个数 = %d\n", count);

    return 0;
}