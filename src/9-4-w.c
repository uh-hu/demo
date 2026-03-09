#include <stdio.h>

int main() {
    int bas = 'a';
    int volumn[26];
    for (int i = 0; i < 26; i++) {
        scanf("%d", &volumn[i]);
    }

    getchar();  

    int seq[1000] = {0};
    char c;
    int index = 0;

    while ((c = getchar()) != '\n'&& c != EOF ) {
        seq[index] = (int)c - bas;
        index++;
    }

    int car = 0;   
    int num = 1;   

    for (int j = 0; j < index; j++) {
        int v = volumn[seq[j]];

        if (car + v <= 100) {
            car += v;  
        } else {
            num++;     
            car = v;   
        }
    }

    printf("%d ", num);
    printf("%d", car);

    return 0;
}
