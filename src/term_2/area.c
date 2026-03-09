#include <stdio.h>

int max(int a, int b){
    if (a>b)
    return a;
    else 
    return b;
}
int min(int a,int b){
    if (a>b)
    return b;
    else 
    return a;
}
int main(){
    int Ax1,Ay1,Ax2,Ay2,Bx1,By1,Bx2,By2;
    scanf("%d%d%d%d%d%d%d%d",&Ax1,&Ay1,&Ax2,&Ay2,&Bx1,&By1,&Bx2,&By2);
    int max_Ax=max(Ax1,Ax2);
    int min_Ax=min(Ax1,Ax2);
    int max_Bx=max(Bx1,Bx2);
    int min_Bx=min(Bx1,Bx2);
    int max_Ay=max(Ay1,Ay2);
    int min_Ay=min(Ay1,Ay2);
    int max_By=max(By1,By2);
    int min_By=min(By1,By2);
    int x1=min(max_Ax,max_Bx);
    int x2=max(min_Ax,min_Bx);
    if (x1-x2<0){
    printf("0");
    return 0;}
    int y1=min(max_Ay,max_By);
    int y2=max(min_Ay,min_By);
    if (y1-y2<0){
    printf("0");
    return 0;}
    printf("%d", (x1-x2)*(y1-y2));
}