#include <stdio.h>
int main(){
    char seq[100];
    char belt[100] = {0};   
    int len=0;

    scanf("%s",seq);

    for (int i = 0; seq[i] != '\0'; i++) {
        if (seq[i] == 'i') {
            for (int l=0, r = len - 1; l < r; l++, r--) {
                char tmp = belt[l];
                belt[l] = belt[r];
                belt[r] = tmp;
            }
        } else {
            belt[len] = seq[i];
            len++;
        }
    }

    belt[len] = '\0';

    printf("%s",belt);
    return 0;
}