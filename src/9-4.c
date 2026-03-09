#include <stdio.h>
int sum(int n, int x){
    int s = x;
    int k = n;
    int count = 0;
    while (s > 0){
        s -= k;
        k++;
        count++;
        if (s == 0 && count > 1) return count;
    }
    return 0;
}

void print(int start,int count){
    for (int i=0;i<count;i++){
        if (i==count-1){
            printf("%d",start+i);
            break;
        }
        printf("%d+",start+i);
    }
}
int main(){
    int target;
    int count[1000]={0};
    scanf("%d",&target);
    for (int i=1;i<target;i++){
        count[i] = sum(i,target);
        
    }
    int found=0;
    int index=0;    
    for (int i=0;i<1000;i++){
        if (count[i]>found){
            found=count[i];
            index=i;
        }
    }
    int start=index;
    printf("%d=",target);
    print(start,found);
    return 0;

}