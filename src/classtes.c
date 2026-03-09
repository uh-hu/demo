#include <stdio.h>
int main(void){
    struct date
    {
        int year;
        int month;
        int day;
    };
    struct  date A;
    scanf("%d %d %d",&A.year,&A.month,&A.day);
    struct date B;
    scanf("%d %d %d",&B.year,&B.month,&B.day);
    if (A.year<B.year)
    {
        printf("1");
    }
    if (A.year==B.year)
    {
        if (A.month<B.month)
        {
            printf("1");
        }
        if (A.month==B.month)
        {
            if (A.day<B.day)
            {
                printf("1");
            }
            if (A.day==B.day)
            {
                printf("0");
            }
            if (A.day>B.day)
            {
                printf("-1");
            }
            
        }
        if (A.month>B.month)
        {
            printf("-1");
        }
        
    }
    
}