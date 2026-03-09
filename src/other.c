#include <stdio.h>
#include <string.h>

int main() {
    char s1[81], s2[81];
    char result[81];
    int i = 0, j = 0;
    int len1, len2;

    // 读取两行字符串
    fgets(s1, sizeof(s1), stdin);
    fgets(s2, sizeof(s2), stdin);

    // 去掉换行符
    s1[strcspn(s1, "\n")] = '\0';
    s2[strcspn(s2, "\n")] = '\0';

    len1 = strlen(s1);
    len2 = strlen(s2);

    while (i < len1) {
        // 判断从 s1[i] 开始是否匹配 s2
        if (strncmp(&s1[i], s2, len2) == 0) {
            i += len2;   // 跳过子串 s2（删除）
        } else {
            result[j++] = s1[i++];
        }
    }

    result[j] = '\0';

    printf("%s\n", result);

    return 0;
}
