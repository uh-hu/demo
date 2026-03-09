#include <stdio.h>
#include <string.h>
typedef struct User
{
char name[11];
char phone[11];}User;


void copy10(char *out,char *input){
    int i;
    for ( i=0;i<10&&input[i]!='\0';i++){
        out[i]=input[i];
    }
    out[i]='\0';
}
int main(){
    User user[50];
    int n;
    scanf("%d",&n);
    for (int i=0;i<n;i++){
        char name[101],phone[101];
        scanf("%s %s",name,phone);
        copy10(user[i].name,name);
        copy10(user[i].phone,phone);
    }
    for (int i=0;i<n;i++){
        for (int j=0;j<n-1-i;j++){
            if (strcmp(user[j].name,user[j+1].name)>0){
            User temp = user[j];
                user[j] = user[j + 1];
                user[j + 1] = temp;}
        }
    }
    for (int i = 0; i < n; i++) {
        printf("%12s%12s\n", user[i].name, user[i].phone);
    }
    return 0;
}

