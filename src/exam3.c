#include <stdio.h>

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    
    int board[10][10];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &board[i][j]);
        }
    }
    

    int mark[10][10] = {0};
    
  
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < m) {
            if (j + 2 < m && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2]) {
             
                int color = board[i][j];
                while (j < m && board[i][j] == color) {
                    mark[i][j] = 1;
                    j++;
                }
            } else {
                j++;
            }
        }
    }
    

    for (int j = 0; j < m; j++) {
        int i = 0;
        while (i < n) {
            if (i + 2 < n && board[i][j] == board[i+1][j] && board[i][j] == board[i+2][j]) {

                int color = board[i][j];
                while (i < n && board[i][j] == color) {
                    mark[i][j] = 1;
                    i++;
                }
            } else {
                i++;
            }
        }
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mark[i][j] == 1) {
                printf("0 ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
    
    return 0;
}
