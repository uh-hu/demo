/* 本次作业由本人独立实现，如有抄袭行为，愿承担由此带来的一切不良后果 */
#include <stdio.h>
#include <string.h>

int main(){
int s;
int times[26]={0};
while ((s = getchar()) != EOF)    {
        if (s >= 'a' && s <= 'z') {
        times[s-'a']++;
            }
    }
int max=0;
for (int i =0;i<26; i++)
    {
        if (times[i]>max)
        {max=times[i];}

}
for (int row=max; row>0;row--){
    for (int i=0;i<26;i++){
        if (times[i]>=row){
            printf("*");
        }
        else{
            printf(" ");
        }
    }
    printf("\n");
}
for(int i=0;i<26;i++){
    printf("%c",i+'a');
}
printf("\n");
return 0;

}