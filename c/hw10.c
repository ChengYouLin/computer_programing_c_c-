#include <stdio.h>
#include <stdlib.h>


// DFS 用於符石消除
int dfs(char **board, int **visited, int i, int j, char target, int n, int m) {

    if(i < 0 || i >= n  || j < 0 || j >= m || visited[i][j] ||  board[i][j] == '#'||board[i][j] != (target)){
        return 0;
    }

    visited[i][j] = 1;

    int count = 1;
    
    count += dfs(board, visited, i - 1, j, target, n, m);
    count += dfs(board, visited, i + 1, j, target, n ,m);
    count += dfs(board, visited, i, j - 1, target, n, m);
    count += dfs(board, visited, i, j + 1, target, n,m);
    
    return count;

}



int main() {
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);


    char **matrix = (char **)malloc(n * sizeof(char *));
    int **visited = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (char *)malloc((m + 1) * sizeof(char));       // +1 為 '\0'
        visited[i] = (int *)calloc(m, sizeof(int));        // 初始化為 0
    }

    // 讀取矩陣
    for(int i = 0; i < n; i++) {
        scanf("%s", matrix[i]); // 每行直接讀入矩陣陣列
    }

    /*
   
    printf("Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        printf("%s\n", matrix[i]);
    }
    */
    int island = 0;

    char target = '.';

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
        
        if(visited[i][j] == 0){
            int total = dfs(matrix, visited, i, j, target, n, m);
            if(total > 0){
                island++;
            }
        }

        }
    }
    
    printf("%d\n", island);
    return 0;
}
