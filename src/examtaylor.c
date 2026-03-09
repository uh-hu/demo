#include <stdio.h>
#include <math.h>

int main() {
    double x, a;
    int n;
    scanf("%lf %lf %d", &x, &a, &n);
    

    double result = 1.0;
    double previous_result = 1.0;
    

    double term = 1.0; 
    
    for (int i = 1; i <= n; i++) {

        term = term * (a - i + 1) * x / i;
        previous_result = result;
        result += term;
    }
    

    double difference = fabs(result - previous_result);

    printf("%.9f %.9f\n", result, difference);
    
    return 0;
}
