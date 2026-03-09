#include <stdio.h>
#include <stdlib.h>
int main(){
    int n;
    scanf("%d",&n);
    int *a=malloc(n*sizeof(int));
    
    for (int i=0;i<n;i++){
        scanf("%d",&a[i]);

    }
    int temp=a[0];
    for (int i=0;i<n;i++){
        if (a[i]>temp)
        {
            temp=a[i];
        }
    }
    free(a);
    printf("%d",temp);
    return 0;
}