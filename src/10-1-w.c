#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX_REC 1000
#define MAX_USER 200

typedef struct {
    int uid;
    time_t t;
} FailRec;

typedef struct {
    int uid;
    time_t join;
    time_t unblock;   
} BlackRec;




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


void format_time(time_t t, char *buf) {
    struct tm *tm = localtime(&t);
    sprintf(buf, "%04d-%02d-%02d %02d:%02d:%02d",
            tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
            tm->tm_hour, tm->tm_min, tm->tm_sec);
}

void updateBlacklist(void) {
    FailRec fails[MAX_REC];
    BlackRec blacks[MAX_USER];
    int fcnt = 0, bcnt = 0;

    FILE *fb = fopen("blacklist.txt", "r");
    if (fb!=NULL) {
        char line[128];
        while (fgets(line, sizeof(line), fb)) {
            int uid; char join[64], unb[64];
            if (sscanf(line, "%d,%[^,],%[^\n]", &uid, join, unb) == 3) {
                blacks[bcnt].uid = uid;
                blacks[bcnt].join = parse_time(join);
                if (strcmp(unb, "INF") == 0)
                    blacks[bcnt].unblock = -1;
                else
                    blacks[bcnt].unblock = parse_time(unb);
                bcnt++;
            }
        }
        fclose(fb);
    }

    FILE *fr = fopen("record.txt", "r");
    if (!fr) return;

    char line[256];
    while (fgets(line, sizeof(line), fr)) {
        int uid;
        char result[32], timestr[64];
        if (sscanf(line, "%d,%*[^,],%*[^,],%[^,],%[^\n]", &uid, result, timestr) == 3) {
            if (strcmp(result, "Failed") == 0) {
                fails[fcnt].uid = uid;
                fails[fcnt].t = parse_time(timestr);
                fcnt++;
            }
        }
    }
    fclose(fr);

    
    for (int i = 0; i < fcnt; i++) {
        int uid = fails[i].uid;

        int already = 0;
        for (int b = 0; b < bcnt; b++) {
            if (blacks[b].uid == uid) {
                already = 1;
                if (blacks[b].unblock == -1)
                    goto next_user;
            }
        }
        if (already==1) goto next_user;

    
        time_t times[20];
        int n = 0;
        for (int j = 0; j < fcnt; j++)
            if (fails[j].uid == uid)
                times[n++] = fails[j].t;

        if (n < 3) goto next_user;


        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++)
                if (times[a] > times[b]) {
                    time_t tmp = times[a];
					 times[a] = times[b]; 
					 times[b] = tmp;
                }

        time_t join = times[n - 1];
        time_t unblock = 0;
        int hit = 0;

        
        if (n >= 5) {
            unblock = -1;
            hit = 1;
        } else {
            for (int k = 0; k < n; k++) {
                int c24 = 0, c48 = 0;
                for (int m = 0; m < n; m++) {
                    double diff = difftime(times[m], times[k]);
                    if (diff >= 0 && diff <= 24 * 3600) c24++;
                    if (diff >= 0 && diff <= 48 * 3600) c48++;
                }
				
                if (c48 >= 4) {
                    unblock = join + 7 * 24 * 3600;
                    hit = 1;
                    break;
                }
                if (c24 >= 3) {
                    unblock = join + 48 * 3600;
                    hit = 1;
                    break;
                }
            }
        }
        if (!hit) goto next_user;

        blacks[bcnt].uid = uid;
        blacks[bcnt].join = join;
        blacks[bcnt].unblock = unblock;
        bcnt++;

    next_user:;
    }

    fb = fopen("blacklist.txt", "w");
    for (int i = 0; i < bcnt; i++) {
        char buf1[64], buf2[64];
        format_time(blacks[i].join, buf1);
        if (blacks[i].unblock == -1)
            fprintf(fb, "%d,%s,INF\n", blacks[i].uid, buf1);
        else {
            format_time(blacks[i].unblock, buf2);
            fprintf(fb, "%d,%s,%s\n", blacks[i].uid, buf1, buf2);
        }
    }
    fclose(fb);
}
