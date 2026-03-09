#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>


typedef struct 
{ int id;
    char name[64];
    char pwd[64];

} User;
typedef struct {
    int id;
    time_t join;
    time_t unblock;   
} BlackRec;


//解析时间为秒
time_t parse_time(const char *s) {
    int y,M,d,h,m,sec;
    struct tm t={0};
    if (sscanf(s, "%d-%d-%d %d:%d:%d", &y,&M,&d,&h,&m,&sec) != 6)
        return 0;
    t.tm_year = y - 1900;
    t.tm_mon  = M - 1;
    t.tm_mday = d;
    t.tm_hour = h;
    t.tm_min  = m;
    t.tm_sec  = sec;
    t.tm_isdst = -1;
    return mktime(&t);
}





int login(int id,char *pwd , char *now){
    int fcnt=0,bcnt=0;
    BlackRec blacks[200];
  
    FILE *fb=fopen("blacklist.txt","r");
    //读入黑名单
    if(fb!=NULL){
        char line[128];
        while (fgets(line , sizeof(line),fb)){
            int id; char join[64],unb[64];
            if (sscanf (line , "%d,%63[^,],%63[^\n]",&id, join,unb)==3){
                blacks[bcnt].id=id;
                blacks[bcnt].join=parse_time(join);
                if (strcmp(unb,"INF")==0)
                    blacks[bcnt].unblock=-1;
                else blacks[bcnt].unblock=parse_time(unb);
                bcnt++;
            }

        }
        fclose(fb);


    }

    //读取已有用户信息
      User users[1000];
      FILE *fr=fopen("users.txt","r");
      if (fr!=NULL){
        char line[128];
        while(fgets(line,sizeof (line),fr)){
            sscanf(line , "%d,%63[^,],%63[^,],%*d",&users[fcnt].id,users[fcnt].name,users[fcnt].pwd);
            fcnt++;
        }
        fclose(fr);


            




    //未注册用户0
    int a=0;
    for (int i=0;i<fcnt;i++){
        if(users[i].id==id)
        a++;
    }
    if (a==0) return 0;

    //密码错误1
for (int i = 0; i < fcnt; i++) {
    if (users[i].id == id) {
        if (strcmp(users[i].pwd, pwd) != 0)
            return 1;
        
        break;
    }
}




    //禁用期2
    time_t nowt=parse_time(now);
    for (int i=0;i<bcnt;i++){
        if(blacks[i].id==id){
           if(nowt>=blacks[i].join&&blacks[i].unblock==-1) return 2;//登陆时间小于join
            if((nowt)>=blacks[i].join&&nowt<blacks[i].unblock) return 2;
        }

    }
    return 3;

    //成功3
}
}