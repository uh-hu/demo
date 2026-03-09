#include <stdio.h>

int main(void) {
    char s[300];
    int count[300]={0};
    scanf("%s",&s);
    int coun=-1;
    int ord=0;
    for (int i=0;s[i]!='\0';i++){
        for (int k = i+1; s[k]!='\0'; k++)
        {   if (s[i]==s[k])
        {
             coun = k-i-1;
             count[ord]=coun;
             ord++;
        }
        
        }
           
    }
int max=count[0];
    if (ord!=0)
    {   
        for (int  i = 0; i < ord; i++)
        {
            if (count[i]>max)
            {
                max=count[i];
            }
        }
        
    
    printf("%d",max);}
    else
    {
        printf("-1");
    }
    
    return 0;
}
