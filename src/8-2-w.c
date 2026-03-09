#include <stdio.h>
#include "calc.h"
int main()
{
    int n,k;
    
    scanf("%d%d",&n,&k);
    double arr[n];
    for (int i=0;i<n;i++){
        scanf("%lf",&arr[i]);
    }
    double crr[k];
    double brr[k];
    for (int a=0;a<k;a++){
        double m=1.0;
        brr[a]=m+a;
    }
                
    for(int j=0;j<n-k+1;j++){
       int m=0;
       int h=j;
        while   (m<k)
        {
            crr[m]=arr[h];
            m++;
            h++;
        }
        
       double result=WEIGHTED_SUM(crr,brr,k)/k;
        printf("%.2lf\n",result);
    }




    return 0;
}