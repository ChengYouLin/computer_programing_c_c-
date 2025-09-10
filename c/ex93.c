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

int dfs(char board[5][7],int visited[5][7], int i, int j) {
    printf("dfs:%d %d\n",i,j);
    visited[i][j] = 1;
    if (board[i][j] == 'W'){
        visited[i][j] = 3;
    }
    if(board[i][j] != 'w' && board[i][j] != 'W') {//是某個屬性且未超過邊界且未走過
        visited[i][j] = 2;
        return 0;
    }
    int count = 1;//加上標記走訪 檢查直排三個或橫排三個、標記消除的符石
    if(i - 1 >= 0 && visited[i - 1][j] == 0) count += dfs(board,visited, i - 1, j);
    if(i + 1 < 5 && visited[i + 1][j] == 0) count += dfs(board,visited, i + 1, j);
    if(j - 1 >= 0 && visited[i][j - 1] == 0) count += dfs(board,visited ,i, j - 1);
    if(j + 1 < 7 && visited[i][j + 1] == 0) count += dfs(board, visited,i, j + 1);
    return count;
}

int checkHorizontal(int arr[5][6], int row, int col) {
    int count = 1;
    for (int i = col - 1; i >= 0 && arr[row][i] == arr[row][col]; i--) {
        count++;
    }
    for (int i = col + 1; i < 6 && arr[row][i] == arr[row][col]; i++) {
        count++;
    }
    return count >= 3;
}

int checkVertical(int arr[5][6], int row, int col) {
    int count = 1;
    for (int i = row - 1; i >= 0 && arr[i][col] == arr[row][col]; i--) {
        count++;
    }
    for (int i = row + 1; i < 6 && arr[i][col] == arr[row][col]; i++) {
        count++;
    }
    return count >= 3;
}

#if 0

//座標類型
typedef struct{
    int y;
    int x;
}Point;

//準備一個stack
Point stack[30];
int top = -1;

//檢查stack是否為空
int isEmpty(){
    if(top == -1){
        return 1;
    }else{
        return 0;
    }
}

//把東西放進stack
bool push(Point currentpos){
    if(top >= 29){
        return false;
    }else{
        top++;
        stack[top] = currentpos;
        return true;
    }
}

//從stack裡拿出東西
Point pop(){
    if(isEmpty()){
        Point wrong = { -1 , -1 };
        return wrong;
    }else{
        Point result = stack[top];
        top--;
        return result;
    }
}

Point getTop(){
    if(!isEmpty()){
        return stack[top];
    }
}
#endif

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
            sscanf(input,"s",title);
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

#if 0
    for(int i=0;i<count;i++){
        printf("%s ",team[i].title);
        printf("%s ",team[i].name); 
        printf("%s ",team[i].type);
        printf("%lf ",team[i].attack);
        printf("%lf\n",team[i].recovery);
    }
    for (int i=0;i<N;i++){
        for (int j=0;j<6;j++){
            printf("%c ",fall[i][j]);
        }
        printf("\n");
    }  
    printf("\n");
    for (int i=0;i<5;i++){
        for (int j=0;j<6;j++){
            printf("%c ",stage[i][j]);
        }
        printf("\n");
    }
#endif
    int visited[5][7] = {0};
    int trash = 0;

    for(int i = 0; i < 5; i++){//圖中的每一個點 或待定
        for (int j = 0; j < 6; j++){
            if(visited[i][j] == 0 && (stage[i][j] == 'w' || stage[i][j] == 'W')){//沒走過且是某個特定石頭
                trash += dfs(stage,visited,i,j);
                //計算某特定屬性攻擊力
            }
        }
    }
    int wcount = 0,Wcount = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 6; j++) {
            if (checkHorizontal(visited,i, j) && (visited[i][j] == 1)) {
                wcount += 1;
            }
            if (checkVertical(visited,i, j) && (visited[i][j] == 1)) {
                wcount += 1;
            }
            if (checkHorizontal(visited,i, j) && (visited[i][j] == 3)) {
                Wcount += 1;
            }
            if (checkVertical(visited,i, j) && (visited[i][j] == 3)) {
                Wcount += 1;
            }
        }
    }
    /*for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            visited[i][j]=0;
        } 
    }*/
    
    printf("%d\n",wcount);
    printf("%d\n",Wcount);
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 6; j++){
            printf("%d ",visited[i][j]);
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