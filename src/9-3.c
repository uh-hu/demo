#include <stdio.h>
#include <string.h>
int main(){
    char s[1000];
    char ch[128]={'\0'};
    fgets(s,1000,stdin);
     s[strcspn(s, "\n")] = '\0';

    for (int i=0;s[i]!='\0';i++){
        ch[i]=s[i];
        int count=0;
        for (int j=i;j>=0;j--){
            if (ch[i]==ch[j]) count++;
            
        }
        if (count>1){
            ch[i]=0;
        }
    }
    char new_ch[128]={'\0'};
            int j=0;
    for(int i=0;i<128;i++){
        if(ch[i]!='\0'){ 
            new_ch[j]=ch[i];
            j++;
        }
    }

    int count[128]={0};
    for (int i=0;new_ch[i]!='\0';i++){
        for (int k=0;s[k]!='\0';k++){
            if(new_ch[i]==s[k]) count[i]++;
        }
    }

    struct Node{
        char c;
        int cnt;
        int id;
    };
    struct Node arr[128];
    for (int i=0;new_ch[i]!='\0';i++){
        arr[i].c=new_ch[i];
        arr[i].cnt=count[i];
        arr[i].id=i;
    }
   for(int i=0; new_ch[i]!='\0'; i++){
        for(int k=i+1; new_ch[k]!='\0'; k++){
            if(arr[k].cnt > arr[i].cnt){
                struct Node tmp = arr[i];
                arr[i] = arr[k];
                arr[k] = tmp;
            }
            else if(arr[k].cnt == arr[i].cnt && arr[k].id < arr[i].id){
                struct Node tmp = arr[i];
                arr[i] = arr[k];
                arr[k] = tmp;
            }
        }
    }
    int n=0;
    for (int i=0;new_ch[i]!='\0';i++){
        n++;
    }
    for(int i=0; i<n; i++){
        int pos = i % 4;

        
            printf("%c-%d", arr[i].c, arr[i].cnt);

        if(pos == 3) printf("\n");
        else if(i != n-1) printf(" ");
    }

    if(n % 4 != 0) printf("\n");
    

    return 0;    
}