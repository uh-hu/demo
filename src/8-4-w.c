#include <stdio.h>

int main() {
    int n;
    
    scanf("%d", &n);
    
    int code[n];
    
    for (int i = 0; i < n; i++) {
        scanf("%d", &code[i]);
    }
    
    int k;
    
    scanf("%d", &k);
    
    int res[n]; 
    
    if (k == 0) {
        
        for (int i = 0; i < n; i++) {
            res[i] = 0;
        }
    } else if (k > 0) {

        for (int i = 0; i < n; i++) {
            int sum = 0;
            for (int j = 1; j <= k; j++) {

                int idx = (i + j) % n;
                sum += code[idx];
            }
            res[i] = sum;
        }
    } else {
    
        int abs_k = -k;
        for (int i = 0; i < n; i++) {
            int sum = 0;
            for (int j = 1; j <= abs_k; j++) {
        
                int idx = (i - j + n) % n;
                sum += code[idx];
            }
            res[i] = sum;
        }
    }
    
    
    for (int i = 0; i < n; i++) {
        printf("%d ", res[i]);
    }
    
    return 0;
}