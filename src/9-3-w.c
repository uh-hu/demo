#include <stdio.h>
#include "calc.h"

int is_male(char c)
{
    if ( c=='M') return 1;
    else return 0;
}


int main(){
    struct Users{
        double id;
        double sex;
        double age;
    };
    struct Users arr[1000];
    FILE *fp=fopen("data.txt","r");
    char c;
    int i=0;
    while ((c=fgetc(fp))!=EOF){
        arr[i].id=fscanf(fp,"%lf",&arr[i].id);
        char temp;fsannf(fp,"%c",&temp);if (temp=='M'){arr[i].sex=1.0;}else arr[i].sex=-1.0;
        arr[i].age=fsancf(fp,"%lf",&arr[i].age);
        i++;}
        fclose(fp);
    double aver_age=AVERAGE(arr[i].age,i);
    double max_age=MAX(arr[i].age,i);
    int M_num=COUNTIF(arr[i].sex,is_male,i);    

    



    return 0;
}