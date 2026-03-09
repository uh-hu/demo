/* 本次作业由本人独立实现，如有抄袭行为，愿承担由此带来的一切不良后果 */

#include <stdio.h>
#include <string.h>
int is_expansion(int c1 , int  c2){
    if (c1>=c2)
    return 0;
    if (c1>='a' && c1<='z' && c2>='a' && c2<='z')
    return 1;  
    if (c1>='A' && c1<='Z' && c2>='A' && c2<='Z')
    return 1;   
    if (c1>='0' && c1<='9' && c2>='0' && c2<='9')
    return 1;
    return 0;
}

int main(){

    int c;
    int pre_c=EOF;
    while ((c=getchar())!=EOF){
       if (c=='-'){
        if (pre_c ==EOF){
            putchar('-');
            pre_c='-';
        }else {
            int next_c=getchar();

            if (next_c==EOF){
    putchar('-');
    break;}
    if (is_expansion(pre_c,next_c)){
        for (int i = pre_c + 1; i<next_c;i++){
            putchar(i);
        }
    }
           putchar(next_c);
           pre_c=next_c;


}
else {
    putchar('_');
    pre_c='-';
}
       }
    }
}
