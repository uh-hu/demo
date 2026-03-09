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
    time_t unblock;   /* unblock == -1 表示 INF */
} BlackRec;

/*结构体tm说明
struct tm {
    int tm_year;  // 从 1900 开始
    int tm_mon;   // 0~11，以0作为1月
    int tm_mday;  // 1~31
    int tm_hour;  // 0~23
    int tm_min;   // 0~59
    int tm_sec;   // 0~60
};

*/
/* 解析时间字符串 */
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

/* 格式化时间     tm是指针，不能用.来输出，必须用箭头*/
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

    /* ---------- 1. 读取原有黑名单 ---------- */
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

    /* ---------- 2. 读取失败交易记录 ---------- */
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

    /* ---------- 3. 逐用户统计 ---------- */
    for (int i = 0; i < fcnt; i++) {
        int uid = fails[i].uid;

        /* 已在黑名单且永久封禁 */
        int already = 0;
        for (int b = 0; b < bcnt; b++) {
            if (blacks[b].uid == uid) {
                already = 1;
                if (blacks[b].unblock == -1)
                    goto next_user;
            }
        }
        if (already==1) goto next_user;

        /* 收集该用户失败时间 */
        time_t times[20];
        int n = 0;
        for (int j = 0; j < fcnt; j++)
            if (fails[j].uid == uid)
                times[n++] = fails[j].t;

        if (n < 3) goto next_user;

        /* 排序 */
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++)
                if (times[a] > times[b]) {
                    time_t tmp = times[a];
					 times[a] = times[b]; 
					 times[b] = tmp;
                }

        time_t join = times[n - 1];//更新加入时间
        time_t unblock = 0;
        int hit = 0;// hit标记是否黑名单

        /* 任意时间 5 次 */
        if (n >= 5) {
            unblock = -1;
            hit = 1;
        } else {
            for (int k = 0; k < n; k++) {//k为开始失败时间，m遍历所有失败时间
                int c24 = 0, c48 = 0;
                for (int m = 0; m < n; m++) {
                    double diff = difftime(times[m], times[k]);//differtime计算秒数差
                    if (diff >= 0 && diff <= 24 * 3600) c24++;
                    if (diff >= 0 && diff <= 48 * 3600) c48++;
                }
				//先判断48小时，防止重复放入黑名单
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

    /* ---------- 4. 写回黑名单 ---------- */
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
