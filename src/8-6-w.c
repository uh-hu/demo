#include <stdio.h>

int len(const char *p) {
    int n = 0;
    while (p[n] != '\0') n++;
    return n;
}

int match_at( char *s, int pos,  char *word, int wlen, int slen) {
    if (pos + wlen > slen) return 0;
    for (int i = 0; i < wlen; i++) {
        if (s[pos + i] != word[i]) return 0;
    }
    return 1;
}

int main(void) {
    char sequence[105];
    char word[105];
    scanf("%s", &sequence); 
    scanf("%s", &word)  ;

    int slen = len(sequence);
    int wlen = len(word);

    int maxk = 0;
    for (int i = 0; i <= slen - wlen; i++) {
        if (match_at(sequence, i, word, wlen, slen)==0) continue;
        int k = 0;
        int pos = i;
        while (match_at(sequence, pos, word, wlen, slen)==1) {
            k++;
            pos += wlen;
        }
        if (k > maxk) maxk = k;
    }

    printf("%d\n", maxk);
    return 0;
}
