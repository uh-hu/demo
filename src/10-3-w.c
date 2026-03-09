#include <stdio.h>
#include "calc.h"
#include <time.h>

#define THREE_HOUR 10800
//用户信息，时间和交易结果
typedef struct 
{
    int result;
    time_t t;
}user;


//解析时间，忽略年月日差异  
time_t parse_time(const char *s) {
    int y,M,d,h,m,sec;
    struct tm t={0};
    if (sscanf(s, "%d-%d-%d %d:%d:%d", &y,&M,&d,&h,&m,&sec) != 6)
        return 0;
    t.tm_year = 0;
    t.tm_mon  = 0;
    t.tm_mday = 0;
    t.tm_hour = h;
    t.tm_min  = m;
    t.tm_sec  = sec;
    t.tm_isdst = -1;
    return mktime(&t);
}


void checkLinearCorrelation(){
    user users[1000];
    double t[8]={1,2,3,4,5,6,7,8};
    double num[8]={0};
    int fnct=0;
    FILE *fp=fopen("record.txt","r");if (fp!=NULL)
    {
        char line [128];
    while (fgets(line ,sizeof(line),fp)){
        char tt[64],result[32];
        sscanf(line ,"%*d,%*[^,],%*f,%15[^,],%31[^\n]",&result,&tt);
        if (strcmp(result , "Failed")==0) users[fnct].result=0;
        else users[fnct].result=1;
        users[fnct].t=parse_time(tt);
        fnct++;
    }

    }
    for (int i=0;i<fnct;i++){
    int index=users[i].t/THREE_HOUR;
    if (users[i].result=1) num[index]++;

}
    double final=CORREL(t,num,8);

    FILE *fr=fopen("result.txt","w");
    if (final<0){
        double ffinal=-final;
        if (ffinal<0.8)
            fprintf(fr,"Not Linear");
        else   fprintf(fr,"Linear");
        
    }
    if (final>=0){
        if (final<0.8)
            fprintf(fr,"Not Linear");
        else   fprintf(fr,"Linear");
        
    }
    
}