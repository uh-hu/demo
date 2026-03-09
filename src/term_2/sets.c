#include <stdio.h>

int main(){
    int A[100]={0},B[100]={0};
    int input1;
    int i=0;
    while (scanf("%d",&input1)!=-1){
        A[i]=input1;
        i++;
    }
    int j=0;
    int input2;
    while (scanf("%d",&input2)!=-1){
        B[j]=input2;
        j++;
    }
    for(int k=0;k<i;k++){
        printf("%d ",A[k]);
    }
      for(int k=0;k<j;k++){
        printf("%d ",B[k]);
    }
}