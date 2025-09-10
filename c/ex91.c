#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct{
    char title[20];
    char name[200];
    char type[10];
    double attack;
    double recovery;
}monster;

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
        Point wrong = { 1 , 1 };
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

//定義試探方向的順序
enum direct{
    up,down,left,right
};

//讓走過的不能走
typedef struct{
    int dir;//當前試探方向
    bool isFind;//是否走過 0 False 沒有走過 1 True 有走過
    char stone;//紀錄當前符石
}Pos_state;

enum attributes{
    w,W,f,F,e,E,l,L,d,D,h,H
};

//判斷是否同一個屬性
bool same_attributes(int stone,int move_to){
    if(stone == move_to){
        return true;
    }else if(stone%2 == 1 && move_to == stone+1){
        return true;
    }else if(stone%2 == 0 && move_to == stone-1){
        return true;
    }else{
        return false;
    }
}

int main(void){
    char input[500];
    monster team[6];
    int count = 0,board = 0,stay = 0,N = 0,row = 0;
    char fall[10000][7];
    char stage[5][7];
    while(fgets(input,sizeof(input),stdin) != NULL){
        if(strcmp(input,"--------------------\n") == 0){
            board = 1;
        }
        if(strcmp(input,"------\n") == 0){
            stay = 1;
        }
        if(board != 1){
            sscanf(input,"----%[^-]",team[count].title);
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
    
    //設置起點
    Point start = {0,0};

    //準備二維陣列紀錄必要數據
    Pos_state pathMap[5][7] = {0};

    //起點標記走過 進入stack
    pathMap[start.y][start.x].isFind = true;
    pathMap[start.y][start.x].stone = stage[0][0];
    push(start);

    //找路
    Point current = start;
    Point searchPos;
    /*bool isFindEnd = false;*/

    while (!isEmpty()){
        //確定試探點
        searchPos = current;
        printf("%d,%d",getTop().y,getTop().x);
        switch (pathMap[current.y][current.x].dir) {
        case up:
            searchPos.y--;
            // 改變試探方向
            pathMap[current.y][current.x].dir = down;
            break;
        case down:
            searchPos.y++;
            // 改變試探方向
            pathMap[current.y][current.x].dir = left;
            break;
        case left:
            searchPos.x--;
            // 改變試探方向
            pathMap[current.y][current.x].dir = right;
            break;
        case right:
            searchPos.x++;
            // 改變試探方向
            pathMap[current.y][current.x].dir = up;
            break;
    }

    if (searchPos.y >= 0 && searchPos.y < 5 && searchPos.x >= 0 && searchPos.x < 7 &&
        pathMap[searchPos.y][searchPos.x].isFind == 0 &&
        same_attributes(pathMap[current.y][current.x].stone, stage[searchPos.y][searchPos.x]) == true) {
        // 標記走過
        pathMap[searchPos.y][searchPos.x].isFind = 1;
        // 丟進stack
        push(searchPos);
        // 走
        current = searchPos;
        printf("%d,%d", getTop().y, getTop().x);
    } else { // 退回
        pop();
        current = getTop();
    }
        
        /*if(current.y == endPos.y && current.x == endPos.x){ //找到終點哩
            isFindEnd = true;
            break;
        }*/
        if(isEmpty()){ //stack空了
            break;
        }
    }
    
    //檢查是否連續

    


    /*printf("-------------------------------------------\n");
    for (int i = 0; i < 6; i++) {
        printf("| %-40s|\n| Damage : %-10.0lf| Recovery : %-8.0lf|\n", name, attack, recovery);
        printf("-------------------------------------------\n");
    }*/

    return 0;
}