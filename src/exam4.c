#include <stdio.h>
#include <string.h>

int main() {
    int n;
    scanf("%d",&n);
        FILE *fp = fopen("output.txt","w");
    if (fp == NULL){
        return 1;
    }
    

    if (n>=10) {
        fprintf(fp,"Please input 1-9.\n");
        return 0;
    }

    struct Singer {
        int number;      
        char name[15];   
        int scores[5];   
        int total;       
    };
    
    struct Singer singers[10];
    
    // 读入歌手信息
    for (int i=0; i<n;i++) {
        scanf("%d %s", &singers[i].number, singers[i].name);
        for (int j =0; j<5;j++) {
            scanf("%d",&singers[i].scores[j]);
        }
    }
    for(int i=0;i<n;i++){
        for (int j=i+1;j< n;j++) {
            if (singers[i].number==singers[j].number) {
                fprintf(fp,"Please input the correct number.\n");
                return 0;
            }
        }
    }
    
    for (int i=0;i<n;i++) {
        int max=singers[i].scores[0];
        int min=singers[i].scores[0];
        int sum=0;

        for (int j=0;j<5;j++) {
            if (singers[i].scores[j] > max) max=singers[i].scores[j];
            if (singers[i].scores[j] < min) min=singers[i].scores[j];
            sum+=singers[i].scores[j];
        }

        singers[i].total=sum-max-min;
    }
    

    for (int i=0;i<n-1;i++) {
        for (int j=0;j<n-1-i;j++) {
            if (singers[j].total<singers[j + 1].total) {
                struct Singer temp = singers[j];
                singers[j] = singers[j + 1];
                singers[j + 1] = temp;
            } else if (singers[j].total==singers[j + 1].total) {
                if (singers[j].number>singers[j + 1].number) {
             
                    struct Singer temp=singers[j];
                    singers[j]=singers[j+1];
                    singers[j+1]=temp;
                }
            }
        }
    }

     int current_rank=1;
    int prev_total=singers[0].total;
    
    for (int i=0;i<n;i++) {
    
        if (singers[i].total<prev_total) {
            current_rank=i+1;
        }
        
        fprintf(fp, "%4d%4d%10s%5d\n", current_rank, singers[i].number, singers[i].name, singers[i].total);
        prev_total=singers[i].total;
    }
    
    fclose(fp);
    return 0;
}




