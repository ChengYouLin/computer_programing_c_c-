#include <stdio.h>
#include <stdlib.h>



int main(){
    int n = 0, move = 0;
    scanf("%d %d", &n, &move);

    char **matrix = (char **)malloc(n * sizeof(char *));
    int **visited = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (char *)malloc((n + 1) * sizeof(char));       // +1 為 '\0'
        visited[i] = (int *)calloc(n, sizeof(int));        // 初始化為 0
    }

    // 讀取矩陣
    for(int i = 0; i < n; i++) {
        scanf("%s", matrix[i]); // 每行直接讀入矩陣陣列
    }

    // 找起始位置 " # "

    int targetX = 0, targetY = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(matrix[i][j] == '#'){
                targetX = i;
                targetY = j;
            }
        }
    }

    for(int i = 0; i < move ; i++){
        char direction;
        scanf("%c", &direction);
        //printf("%c\n", direction);

        switch (direction){
            case 'A':
                if(targetY - 1 >= 0){
                    targetY--;
                }
                break;
            case 'D':
                if(targetY + 1 < n){
                    targetY++;
                }
                break;
            case 'W':
                if(targetX - 1 >= 0){
                    targetX--;
                }
                break;
            case 'S':
                if(targetX + 1 < n){
                    targetX++;
                }
                break;
        }
        if(direction!='\n'){
            for(int i = 0; i < n; i++){
                for(int j = 0; j < n; j++){
                    if(i == targetX && j == targetY){
                        printf("#");
                    }else{
                        printf(".");
                    }
                }
                printf("\n");
            }
            printf("\n");
        }
    }

    // 最後一次
    char direction;
    scanf("%c", &direction);
    //printf("%c\n", direction);

    switch (direction){
        case 'A':
            if(targetY - 1 >= 0){
                targetY--;
            }
            break;
        case 'D':
            if(targetY + 1 < n){
                targetY++;
            }
            break;
        case 'W':
            if(targetX - 1 >= 0){
                targetX--;
            }
            break;
        case 'S':
            if(targetX + 1 < n){
                targetX++;
            }
            break;
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(i == targetX && j == targetY){
                printf("#");
            }else{
                printf(".");
            }
        }
        printf("\n");
    }




    return 0;



}
