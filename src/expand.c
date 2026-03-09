/* 本次作业由本人独立实现，如有抄袭行为，愿承担由此带来的一切不良后果 */

#include <stdio.h>

int is_valid_expansion(int c1, int c2) {
    if (c1 >= c2) return 0;
    if (c1 >= 'a' && c1 <= 'z' && c2 >= 'a' && c2 <= 'z') return 1;
    if (c1 >= 'A' && c1 <= 'Z' && c2 >= 'A' && c2 <= 'Z') return 1;
    if (c1 >= '0' && c1 <= '9' && c2 >= '0' && c2 <= '9') return 1;
    return 0;
}

int main() {
    int c;
    int prev_c = EOF; 

    
    while ((c = getchar()) != EOF && (c == ' ' || c == '\n' || c == '\t' || c == '\r')) {
       
    }
    if (c != EOF) {
        ungetc(c, stdin); 
    }

   
    while ((c = getchar()) != EOF && c != ' ' && c != '\n' && c != '\t' && c != '\r') {
        
        if (c == '-') {
            if (prev_c == EOF) {
              
                putchar('-');
                prev_c = '-';
            } else {
                
                int next_c = getchar();
                
               
                if (next_c == EOF || next_c == ' ' || next_c == '\n' || next_c == '\t' || next_c == '\r') {
                    putchar('-');
                    break; 
                }
                
               
                if (is_valid_expansion(prev_c, next_c)) {
                    
                    for (int i = prev_c + 1; i < next_c; i++) {
                        putchar(i);
                    }
                    
                    putchar(next_c);
                    prev_c = next_c;
                } else {
                   
                    putchar('-');
                    prev_c = '-';
                
                    ungetc(next_c, stdin);
                }
            }
        } else {
            
            putchar(c);
            prev_c = c;
        }
    }
    
  
    putchar('\n');
    return 0;
}