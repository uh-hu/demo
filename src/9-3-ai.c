#include <stdio.h>

int main(void) {
    char buf[1024];
    /* 读取包含空格的一行 */
    if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
    /* 去掉末尾换行 */
    int len = 0;
    while (buf[len] != '\0') {
        if (buf[len] == '\n') { buf[len] = '\0'; break; }
        ++len;
    }

    int counts[256] = {0};
    int first_pos[256];
    for (int i = 0; i < 256; ++i) first_pos[i] = -1;
    unsigned char order[256];
    int uniq = 0;

    for (int i = 0; buf[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)buf[i];
        if (counts[c] == 0) {
            first_pos[c] = i;
            order[uniq++] = c;
        }
        counts[c]++;
    }

    /* 构造条目数组 */
    struct Entry { unsigned char c; int cnt; int pos; } entries[256];
    int n = 0;
    for (int i = 0; i < uniq; ++i) {
        unsigned char c = order[i];
        entries[n].c = c;
        entries[n].cnt = counts[c];
        entries[n].pos = first_pos[c];
        ++n;
    }

    /* 稳定排序：按 cnt 降序，cnt 相同时按 pos 升序（即先出现的靠前） */
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j + 1 < n; ++j) {
            int swap = 0;
            if (entries[j].cnt < entries[j+1].cnt) swap = 1;
            else if (entries[j].cnt == entries[j+1].cnt && entries[j].pos > entries[j+1].pos) swap = 1;
            if (swap) {
                struct Entry t = entries[j]; entries[j] = entries[j+1]; entries[j+1] = t;
            }
        }
    }

    /* 输出，每行4个，格式为 字符-出现次数，项之间以单空格分隔，行尾无空格 */
    int printed = 0;
    for (int i = 0; i < n; ++i) {
        if (printed % 4 != 0) putchar(' ');
        unsigned char ch = entries[i].c;
        /* 输出字符本身（空格会体现为可见空白）然后 - 然后次数 */
        putchar(ch);
        putchar('-');
        /* 输出整数次数 */
        int val = entries[i].cnt;
        /* 简单整数输出，不使用 sprintf */
        char numbuf[20]; int ni = 0;
        if (val == 0) { numbuf[ni++] = '0'; }
        else {
            int v = val;
            char rev[20]; int ri = 0;
            while (v > 0) { rev[ri++] = '0' + (v % 10); v /= 10; }
            while (ri > 0) numbuf[ni++] = rev[--ri];
        }
        for (int k = 0; k < ni; ++k) putchar(numbuf[k]);

        printed++;
        if (printed % 4 == 0) putchar('\n');
    }
    if (printed % 4 != 0) putchar('\n');

    return 0;
}