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
    scanf("%d %d",&x,&y);
    for (int i=0;i<p;i++){
        for (int j = 0; j< q; j++)
        {   if (x+i<=m && y+j<=n)
        {  A[x-1+i][y-1+j]=B[i][j];
        }
        
          
        }
        
    }
    for (int i=0;i<m;i++){
        for (int j=0;j<n;j++){
            printf("%d ",A[i][j]);
        }
        printf("\n");
    }
}