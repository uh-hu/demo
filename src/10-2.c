#include <stdio.h>

int main(){
    FILE *fp=fopen("filein.c","r");
    int totalchar=0;
    int c;
    int prev=0;
    int order=0;
    int comment=0;
 
    while ((c=fgetc(fp))!=EOF){
        totalchar++;
        if (order==1){
            if (prev=='*'&&c=='/'){
                order=0;
                prev=0;
                continue;
            }else {
                if(!(prev=='*'&&c=='/')){
                    if (prev!=0) comment++;
                }
            }
        }
        if (order==0){
            if (prev=='/'&&c=='*'){
                order=1;
               
                prev=0;
                continue;
            }
        }

        prev=c;
    }
    if (order==1&&prev!=0) comment++;
    fclose(fp);
    int percent=(comment*100)/totalchar;
    printf("%d%%\n",percent);
    return 0;
}