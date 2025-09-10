#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <unistd.h>

typedef struct{
    char name[200];
    char type[10];
    double attack;
    double recovery;
}monster;

int dfs(char board[5][7],int visited[5][7], int i, int j,char stone,char reinstone) {
    printf("dfs:%d %d\n",i,j);
    visited[i][j] = 1;
    if (board[i][j] == reinstone){
        visited[i][j] = 3;
    }
    if(board[i][j] != stone && board[i][j] != reinstone) {//是某個屬性且未超過邊界且未走過
        visited[i][j] = 2;
        return 0;
    }
    int count = 1;//加上標記走訪 檢查直排三個或橫排三個、標記消除的符石
    if(i - 1 >= 0 && visited[i - 1][j] == 0) count += dfs(board,visited, i - 1, j,stone,reinstone);
    if(i + 1 < 5 && visited[i + 1][j] == 0) count += dfs(board,visited, i + 1, j,stone,reinstone);
    if(j - 1 >= 0 && visited[i][j - 1] == 0) count += dfs(board,visited ,i, j - 1,stone,reinstone);
    if(j + 1 < 7 && visited[i][j + 1] == 0) count += dfs(board, visited,i, j + 1,stone,reinstone);
    return count;
}

int checkHorizontal(int arr[5][7], int row, int col) {
    int count = 1;
    for (int i = col - 1; i >= 0 && arr[row][i] == arr[row][col]; i--) {
        count++;
    }
    for (int i = col + 1; i < 6 && arr[row][i] == arr[row][col]; i++) {
        count++;
    }
    return count >= 3;
}

int checkVertical(int arr[5][7], int row, int col) {
    int count = 1;
    for (int i = row - 1; i >= 0 && arr[i][col] == arr[row][col]; i--) {
        count++;
    }
    for (int i = row + 1; i < 6 && arr[i][col] == arr[row][col]; i++) {
        count++;
    }
    return count >= 3;
}

float getscalar(char stage[5][7],int visited[5][7],char stone,char reinstone){
    
    int trash = 0;
    int stonenum = 0;
    int reinnum = 0;
    for(int i = 0; i < 5; i++){//圖中的每一個點 或待定
        for (int j = 0; j < 6; j++){
            if(visited[i][j] == 0 && (stage[i][j] == stone || stage[i][j] == reinstone)){//沒走過且是某個特定石頭
                printf("%d %d\n",i,j);
                trash += dfs(stage,visited,i,j,stone,reinstone);
                //計算某特定屬性攻擊力
            }
        }
    }
    
    printf("%c\n",stone);
    printf("visited:\n");
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            printf("%d ",visited[i][j]);
        } 
        printf("\n");
    }
    printf("\n");
    int eliminate[5][6] = {0};
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 6; j++) {
            if (checkHorizontal(visited,i, j) && (visited[i][j] == 1)) {
                eliminate[i][j] = 1;//如果是一般石頭 eliminate標記成1
                stage[i][j] = 'z';
            }
            if (checkVertical(visited,i, j) && (visited[i][j] == 1)) {
                eliminate[i][j] = 1;
                stage[i][j] = 'z';
            }
            if (checkHorizontal(visited,i, j) && (visited[i][j] == 3)) {
                eliminate[i][j] = 2;//如果是強化石頭 eliminate標記成2
                stage[i][j] = 'z';
            }
            if (checkVertical(visited,i, j) && (visited[i][j] == 3)) {
                eliminate[i][j] = 2;
                stage[i][j] = 'z';
            }
        }
    }
    
    printf("\n");
    printf("eliminate:\n");
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            printf("%d ",eliminate[i][j]);
        } 
        printf("\n");
    }
    int count = 0;
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            if(eliminate[i][j] == 1){
                stonenum += 1;
            }
        } 
    }
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            if(eliminate[i][j] == 2){
                reinnum += 1;
            }
        } 
    }
    printf("num:%d %d\n",stonenum,reinnum);
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            visited[i][j]=0;
        } 
    }
    printf("\n");
    printf("歸零的visited:\n");
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            printf("%d ",visited[i][j]);
        } 
        printf("\n");
    }
    float result = (stonenum*0.25+reinnum*0.4);
    return result;
}

/*void clear(char stage[5][7]){
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            if (stage[i][j] == 0){
                //here not end❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️❗️
            }
        }
    }
    
    
    
}*/

int main(void){
    char input[500];
    monster team[6];
    char title[40];
    int count = 0,board = 0,stay = 0,N = 0,row = 0;
    char fall[10000][7];
    char stage[5][7];
    
    while(fgets(input,sizeof(input),stdin) != NULL){
        if(strcmp(input,"--------------------\n") == 0){
            board = 1;
            continue;
        }
        if(strcmp(input,"------\n") == 0){
            stay = 1;
            continue;
        }
        if(board != 1){
            sscanf(input,"%s",title);
            fgets(input,sizeof(input),stdin);
            sscanf(input,"NAME : %[^\n]",team[count].name); 
            fgets(input,sizeof(input),stdin);
            sscanf(input,"TYPE : %[^\n]",team[count].type);
            fgets(input,sizeof(input),stdin);
            sscanf(input,"ATTACK : %lf",&team[count].attack);
            fgets(input,sizeof(input),stdin);
            sscanf(input,"RECOVERY : %lf",&team[count].recovery);
            count++;
        }else if(board == 1 && stay != 1){
            sscanf(input,"%s",&fall[N][0]);
            N++;
        }else{
            sscanf(input,"%s",&stage[row][0]);
            row++;
        }
    }

    int visited[5][7] = {0};

    float wattack = getscalar(stage,visited,'w','W');
    float lattack = getscalar(stage,visited,'l','L');
    float hattack = getscalar(stage,visited,'h','H');
    float fattack = getscalar(stage,visited,'f','F');
    float eattack = getscalar(stage,visited,'e','E');
    float dattack = getscalar(stage,visited,'d','D');

    
    
    printf("w:%f\n",wattack);
    printf("l:%f\n",lattack);
    printf("h:%f\n",hattack);
    printf("f:%f\n",fattack);
    printf("e:%f\n",eattack);
    printf("d:%f\n",dattack);
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            printf("%d ",visited[i][j]);
        } 
        printf("\n");
    }
    printf("stage:\n");
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            printf("%d ",stage[i][j]);
        } 
        printf("\n");
    }
    //計算每一col消除符石數、從fall中掉落相對應符石數量



    //計算不同屬性怪獸攻擊力

    //qsort


#if 0
    printf("-------------------------------------------\n");
    for (int i = 0; i < 6; i++) {
        printf("| %-40s|\n| Damage : %-10.0lf| Recovery : %-8.0lf|\n", name, attack, recovery);
        printf("-------------------------------------------\n");
    }
#endif
    return 0;

}