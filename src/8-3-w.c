#include <stdio.h>
#include "calc.h"
int main(){
    int n;
    scanf("%d",&n);
    double arr[n];
    for (int  i = 0; i < n; i++)
    {
        scanf("%lf",&arr[i]);
    }
    double ave=AVERAGE(arr,n);

    double di=PERCENTILE_INC(arr,n,0.75);
    int ord=0;
    for (int i = 0; i < n; i++)
    {
        if (arr[i]>ave && arr[i]<di)
        {
            ord++;
           }
        
    }
    






    printf("%d",ord);


    return 0;
}