#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "calc.h"



typedef struct {
    int result; // 1=Success, 0=Failed
    int hour;   // 购买时间的小时
} user;

void checkLinearCorrelation() {
    FILE *fp = fopen("record.txt", "r");
    if (!fp) {
        perror("record.txt open error");
        return;
    }

    user users[1000];
    int fnct = 0;
    char line[256];

    while (fgets(line, sizeof(line), fp)) {
        char status[16], timeStr[32];
        // 只读取扣费结果和购买时间
        if (sscanf(line, "%*[^,],%*[^,],%*[^,],%15[^,],%31[^\n]", status, timeStr) != 2)
            continue;

        users[fnct].result = (strcmp(status, "Success") == 0) ? 1 : 0;

        int hour;
        if (sscanf(timeStr + 11, "%2d", &hour) != 1) continue;//用timeStr来定位小时
        users[fnct].hour = hour;

        fnct++;
    }
    fclose(fp);

    // 统计每个时间段的成功交易数
    double t[8];    // 时间段位置
    double num[8] = {0}; // 成功交易数
    for (int i = 0; i < 8; i++)
        t[i] = i + 1; // 可以用1~8表示时间段

    for (int i = 0; i < fnct; i++) {
        int index = users[i].hour / 3; // 0~7
        if ( users[i].result == 1) {
            num[index]++;
        }
    }
 
    double r = CORREL(t, num, 8);

    FILE *fr = fopen("result.txt", "w");
    if (!fr) return;

    if (fabs(r) >= 0.8)//用<math.h>中的fabs计算绝对值
        fprintf(fr, "Linear\n");
    else
        fprintf(fr, "Not Linear\n");

    fclose(fr);
}
