#include <stdio.h>
#include <string.h>

int main() {
    int columnNumber;
    scanf("%d", &columnNumber);
    
    char result[100];  
    int index = 0;
    
    while (columnNumber > 0) {

        columnNumber--;
    
        result[index++] = 'A' + columnNumber % 26;
        columnNumber /= 26;
    }
    
    for (int i = index - 1; i >= 0; i--) {
        printf("%c", result[i]);
    }
    printf("\n");
    
    return 0;
}
