#include <stdio.h>
#include "calc.h"
int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for (int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    int mx=LARGE(arr,n,3,0);
    if(mx==-1)
    {
        printf("None");
    }
else{
    for (int j=0;j<n;j++){
        if (mx==arr[j])
        {
            printf("%d\n",j+1);
        }        
    }
}

    return 0;
}