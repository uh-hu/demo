#include <stdio.h>
int main(void){
    FILE *fp=fopen("text.txt","w");
    if(!fp) return 0;
    fprintf (fp, "Hello, World!\n");
    fputs("This is a test file.\n",fp);
    fclose(fp);

    FILE *fpr=fopen("text.txt","r");
    if(!fpr) return 0;
    char buf[128];
    while(fgets(buf,sizeof(buf),fpr)){
        printf("%s",buf);}
        fclose(fpr);

}