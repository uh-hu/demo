#include <stdio.h>
int main(){
    int m,n;
    scanf("%d %d",&m,&n);
    int A[m][n];
    for (int i=0;i<m;i++){
        for (int j=0;j<n;j++){
            scanf("%d",&A[i][j]);
        }
    }
    int p,q;
    scanf("%d %d",&p,&q);
    int B[p][q];
    for (int i=0;i<p;i++){
        for (int j=0;j<q;j++){
            scanf("%d",&B[i][j]);
        }
    }

    int x,y; 
    scanf("%d %d", &x, &y);

    int r0 = x - 1;
    int c0 = y - 1;
    if (r0 < m && c0 < n && r0 >= 0 && c0 >= 0) {
        for (int i = 0; i < p; i++){
            int ai = r0 + i;
            if (ai < 0 || ai >= m) continue;
            for (int j = 0; j < q; j++){
                int aj = c0 + j;
                if (aj < 0 || aj >= n) continue;
                A[ai][aj] = B[i][j];
            }
        }
    }

    for (int i = 0; i < m; i++){
        for (int j = 0; j < n; j++){
            if (j) printf(" ");
            printf("%d", A[i][j]);
        }
        printf("\n");
    }
}