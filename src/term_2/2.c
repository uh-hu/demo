#include <stdio.h>

int main() {
    int counts[26] = {0}; // 用来存放26个小写字母的出现次数，初始化为0
    int c;
    int max_count = 0;    // 记录柱状图的最大高度

    // 1. 循环读取输入，直到遇到文件结束符 EOF (Ctrl+Z)
    while ((c = getchar()) != EOF) {
        // 只统计小写字母
        if (c >= 'a' && c <= 'z') {
            counts[c - 'a']++;
        }
    }

    // 2. 遍历数组，找到出现次数最多的字母的次数（确定柱状图总高度）
    for (int i = 0; i < 26; i++) {
        if (counts[i] > max_count) {
            max_count = counts[i];
        }
    }

    // 3. 从上往下按行打印柱状图
    // row 代表当前正在打印的高度层级，从最高层向下递减直到第1层
    for (int row = max_count; row > 0; row--) {
        // 每一行都要遍历26个字母的位置
        for (int i = 0; i < 26; i++) {
            // 如果该字母的出现次数达到了当前的高度层级，就打印 '*'
            if (counts[i] >= row) {
                putchar('*');
            } else {
                // 否则打印空格占位
                putchar(' ');
            }
        }
        putchar('\n'); // 这一行打印完了，换行
    }

    // 4. 最后一行依次打印26个小写字母作为横坐标
    for (int i = 0; i < 26; i++) {
        putchar('a' + i);
    }
    putchar('\n');

    return 0;
}