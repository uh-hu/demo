#include <stdio.h>
#include "calc.h"
int main(){
    int m,n;
    
    FILE *fp=fopen("data.txt","r");
    fscanf(fp,"%d %d",&m,&n);
    double arr[1000];
    for (int i=0;i<m*n;i++){
        fscanf(fp,"%lf",&arr[i]);
    }
    double result=MODE_SNGL(arr,m*n);
    fclose(fp);
    printf("%.0lf",result);
    return 0;
}