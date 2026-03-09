#include <stdio.h>
#include <string.h>

int main() {
    char input[1000];
    fgets(input, sizeof(input), stdin);
    
    // 统计字符出现次数
    int count[256] = {0};
    int order[256]; // 记录每个字符首次出现的位置
    int first_occurrence[256];
    int first_occurrence_count = 0;
    
    // 初始化
    for (int i = 0; i < 256; i++) {
        order[i] = -1;
    }
    
    int len = strlen(input) - 1; // 减去换行符
    
    // 统计字符出现次数和首次出现位置
    for (int i = 0; i < len; i++) {
        char ch = input[i];
        int index = (int)ch;
        
        count[index]++;
        if (order[index] == -1) {
            order[index] = i;
            first_occurrence[first_occurrence_count++] = index;
        }
    }
    
    // 创建字符信息数组
    typedef struct {
        char ch;
        int cnt;
        int pos;
    } CharInfo;
    
    CharInfo char_info[256];
    int info_count = 0;
    
    for (int i = 0; i < first_occurrence_count; i++) {
        int index = first_occurrence[i];
        if (count[index] > 0) {
            char_info[info_count].ch = (char)index;
            char_info[info_count].cnt = count[index];
            char_info[info_count].pos = order[index];
            info_count++;
        }
    }
    
    // 按频率排序，频率相同时按输入顺序排序
    for (int i = 0; i < info_count - 1; i++) {
        for (int j = i + 1; j < info_count; j++) {
            if (char_info[i].cnt < char_info[j].cnt || 
                (char_info[i].cnt == char_info[j].cnt && char_info[i].pos > char_info[j].pos)) {
                CharInfo temp = char_info[i];
                char_info[i] = char_info[j];
                char_info[j] = temp;
            }
        }
    }
    
    // 输出结果
    for (int i = 0; i < info_count; i++) {
        // 特殊处理空格
        if (char_info[i].ch == ' ') {
            printf("#-%d", char_info[i].cnt);
        } else {
            printf("%c-%d", char_info[i].ch, char_info[i].cnt);
        }
        
        // 不是最后一个字符就加空格
        if (i < info_count - 1) {
            printf(" ");
        }
        
        // 每行输出4个
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
    
    // 如果最后一行不满4个，需要换行
    if (info_count % 4 != 0) {
        printf("\n");
    }
    
    return 0;
}
