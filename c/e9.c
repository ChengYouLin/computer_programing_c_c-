#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[101];
    char type[10];
    double attack;
    double recovery;
    double damage;   // 最終傷害
    double recovery_result; // 最終回復
} monster;


int dfsH(int board[6][7], int visited[6][7], int i, int j, char target, int delete[6][7]) {

    if(i < 0 || i >= 5 || j < 0 || j >= 6 || visited[i][j]==1 || board[i][j] == '-'||board[i][j] != (target)){
        return 0;
    }

    visited[i][j] = 1;
    delete[i][j] = 1;

    int count = 1;
    
    count += dfsH(board, visited, i, j - 1, target, delete);
    count += dfsH(board, visited, i, j + 1, target, delete);
    
    return count;
}

int dfsV(int board[6][7], int visited[6][7], int i, int j, char target, int delete[6][7]) {

    if(i < 0 || i >= 5 || j < 0 || j >= 6 || visited[i][j]==1 || board[i][j] == '-'||board[i][j] != (target)){
        return 0;
    }

    visited[i][j] = 1;
    delete[i][j] = 1;

    int count = 1;
    
    count += dfsV(board, visited, i - 1, j, target, delete);
    count += dfsV(board, visited, i + 1, j, target, delete);
    
    return count;
}

// DFS 用於符石消除
int dfs(char board[6][7], int visited[6][7], int i, int j, char target, int delete[6][7]) {

    if(i < 0 || i >= 5 || j < 0 || j >= 6 || visited[i][j] ||  board[i][j] == '-'||board[i][j] != (target)){
        return 0;
    }

    visited[i][j] = 1;
    delete[i][j] = 1;

    int count = 1;
    
    count += dfs(board, visited, i - 1, j, target, delete);
    count += dfs(board, visited, i + 1, j, target, delete);
    count += dfs(board, visited, i, j - 1, target, delete);
    count += dfs(board, visited, i, j + 1, target, delete);
    
    return count;

}

void stageToLower(const char stage[6][7], char back[6][7]){
    for(int i = 0; i <= 5; i++){
        for(int j = 0; j <= 6; j++){
            back[i][j] = tolower(stage[i][j]);
        }
    }
}

// 0W 1w 2F 3f 4E 5e 6L 7l 8D 9d 10H 11h
void countR(const char theBoard, int runestone_count[12]){
    switch(theBoard){
        case'w':
            runestone_count[0] ++;
            break;
        case'W':
            runestone_count[1] ++;
            break;
        case'f':
            runestone_count[2] ++;
            break;
        case'F':
            runestone_count[3] ++;
            break;
        case'e':
            runestone_count[4] ++;
            break;
        case'E':
            runestone_count[5] ++;
            break;
        case'l':
            runestone_count[6] ++;
            break;
        case'L':
            runestone_count[7] ++;
            break;
        case'd':
            runestone_count[8] ++;
            break;
        case'D':
            runestone_count[9] ++;
            break;
        case'h':
            runestone_count[10] ++;
            break;
        case'H':   
            runestone_count[11] ++;
            break;
        default:
            break;
    }
}

void processBoard(char board[6][7], int runestone_count[12], char fall[10000][7], int N, int fall_index[6]) {
    int visited[6][7] = {0};
    int has_match = 1;


    while (has_match) {

        has_match = 0;

        char back[6][7] = {0};
        stageToLower(board, back);

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 6; j++) {

                if (visited[i][j] == 0 && board[i][j] != '-') {

                    char target = back[i][j];
                    int delete[6][7] = {0};
                    int count = dfs(back, visited, i, j, target, delete);

                    if (count >= 3) {

                        int has_horizontal = 0;
                        int has_vertical = 0;

                        int visitedH[6][7] = {0};
                        int deleteH[6][7] = {0};
                        
                        for(int m = 0; m < 5; m++){
                            for(int k = 0; k < 6; k++){
                                    int result = dfsH(delete, visitedH, m, k, 1, deleteH);
                                if(result >= 3){
                                    has_match = 1;
                                    for(int n = 0; n < 6; n++){
                                        if(deleteH[m][n] == 1){
                                            countR(board[m][n], runestone_count);
                                            board[m][n] = '-';
                                        }
                                    }
                                }
                            }
                            
                        }

                        int visitedV[6][7] = {0};
                        int deleteV[6][7] = {0};

                        for(int n = 0; n < 6; n++){
                            for(int k = 0; k < 5; k++){
                            int result = dfsV(delete, visitedV, k, n, 1, deleteV);
                            if(result >= 3){
                                has_match = 1;
                                for(int m = 0; m < 5; m++){
                                    if(deleteV[m][n] == 1){
                                        countR(board[m][n], runestone_count);
                                        board[m][n] = '-';
                                    }
                                }
                            }
                            }
                        }



/*
                        // 水平
                        for (int x = 0; x < 5; x++) {
                            for (int y = 0; y < 6; y++) {
                                if (delete[x][y] == 1) {
                                    has_vertical ++;
                                }
                            }
                            if(has_vertical >= 3){
                                has_match = 1;
                                for (int y = 0; y < 6; y++) {
                                    if (delete[x][y] == 1) {
                                        countR(board[x][y], runestone_count);
                                        //runestone_count[tolower(board[x][y]) - 'a']++; // 累加符石數量
                                        board[x][y] = '-'; // 消除符石
                                    }
                                }
                                // break;
                            }
                            has_vertical = 0;
                        }

                        // 垂直
                        for (int y = 0; y < 6; y++) {
                            for (int x = 0; x < 5; x++) {
                                if (delete[x][y] == 1) {
                                    has_horizontal ++;
                                }
                            }
                            if(has_horizontal >= 3){
                                has_match = 1;
                                for (int x = 0; x < 5; x++) {
                                    if (delete[x][y] == 1) {
                                        // 0W 1w 2F 3f 4E 5e 6L 7l 8D 9d 10H 11h
                                        countR(board[x][y], runestone_count);
                                        //runestone_count[tolower(board[x][y]) - 'a']++; // 累加符石數量
                                        board[x][y] = '-'; // 消除符石
                                    }
                                }
                               // break;
                            }
                            has_horizontal = 0;
                        }
*/
                    // 否則，只有一個符石或兩個
                    // 把走過的地方都復原成沒有走過？？？
                    }else{
                        
                        for (int x = 0; x < 5; x++) {
                            for (int y = 0; y < 6; y++) {
                                visited[x][y] = 0;
                            }
                        }

                    }

                }

            }


        }
        
        // 清理 visited 並讓符石下落
        for (int j = 0; j < 6; j++) {
            for (int i = 4; i >= 0; i--) {
                if (board[i][j] == '-') {
                    for (int k = i - 1; k >= 0; k--) {
                        if (board[k][j] != '-') {
                            board[i][j] = board[k][j];
                            board[k][j] = '-';
                            break;
                        }
                    }
                }
            }
        }


        for (int j = 0; j < 6; j++) {
            for (int i = 4; i >= 0; i--) {
                if(board[i][j] == '-') {
                    board[i][j] = fall[fall_index[j]][j];
                    fall_index[j] -= 1;

                }
            }
        }


        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 6; j++) {
                visited[i][j] = 0;  // 設為 0 // 重置 visited
            }
        }


    }
}

int compare(const void *a, const void *b) {
    monster *m1 = (monster *)a;
    monster *m2 = (monster *)b;
    if (m2->damage > m1->damage) return 1;
    if (m2->damage < m1->damage) return -1;
    return 0;
}

int main(void) {
    char input[500];
    monster team[6];
    int count = 0, board_flag = 0, stay_flag = 0, N = 0, row = 0;
    char fall[10001][7];
    char title[40];
    char stage[5][7];

    // 0W 1w 2F 3f 4E 5e 6L 7l 8D 9d 10H 11h
    int runestone_count[12] = {0}; // 記錄每種類型符石的數量

    while (fgets(input, sizeof(input), stdin) != NULL) {
        if (strcmp(input, "--------------------\n") == 0) {
            board_flag = 1;
            continue;
        }

        if (strcmp(input, "------\n") == 0) {
            stay_flag = 1;
            continue;
        }

        if (!board_flag) {
            sscanf(input,"%s",title);
            fgets(input, sizeof(input), stdin);
            sscanf(input, "NAME : %[^\n]", team[count].name);
            fgets(input, sizeof(input), stdin);
            sscanf(input, "TYPE : %[^\n]", team[count].type);
            fgets(input, sizeof(input), stdin);
            sscanf(input, "ATTACK : %lf", &team[count].attack);
            fgets(input, sizeof(input), stdin);
            sscanf(input, "RECOVERY : %lf", &team[count].recovery);
            count++;
        } else if (board_flag && !stay_flag) {
            sscanf(input, "%s", &fall[N][0]);
            N++;
        } else {
            sscanf(input, "%s", &stage[row][0]);
            row++;
        }

    }

    int fall_index[6] = {N-1, N-1, N-1, N-1, N-1, N-1};

    processBoard(stage, runestone_count, fall, N, fall_index);

    
    for (int i = 0; i < count; i++) {
        team[i].damage = 0;
        switch(toupper(team[i].type[0])){
            case'W':
                if(runestone_count[0] > 0 || runestone_count[1] > 0){
                    team[i].damage = (runestone_count[0]* 0.25  + runestone_count[1] * 0.4 + 0.25) * team[i].attack;
                }
                break;
            case'F':
                if(runestone_count[2] > 0 || runestone_count[3] > 0){
                    team[i].damage = (runestone_count[2]* 0.25  + runestone_count[3] * 0.4 + 0.25) * team[i].attack;
                }
                break;
            case'E': 
                if(runestone_count[4] > 0 || runestone_count[5] > 0){
                    team[i].damage = (runestone_count[4]* 0.25  + runestone_count[5] * 0.4 + 0.25) * team[i].attack;
                }
                break;
            case'L':
                if(runestone_count[6] > 0 || runestone_count[7] > 0){
                    team[i].damage = (runestone_count[6]* 0.25  + runestone_count[7] * 0.4 + 0.25) * team[i].attack;
                }
                break;
            case'D':
                if(runestone_count[8] > 0 || runestone_count[9] > 0){
                    team[i].damage = (runestone_count[8]* 0.25  + runestone_count[9] * 0.4 + 0.25) * team[i].attack;
                }

                break;
            
        }
        
        team[i].recovery_result = 0;
        if(runestone_count[10] > 0 || runestone_count[11] > 0 ){
            team[i].recovery_result = (runestone_count[10]* 0.25 + runestone_count[11] * 0.4 + 0.25) * team[i].recovery;
        }

    }

    qsort(team, count, sizeof(monster), compare);

    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-40s|\n| Damage : %-10.0lf| Recovery : %-8.0lf|\n", team[i].name, team[i].damage, team[i].recovery_result);
        printf("-------------------------------------------\n");
    }

    return 0;
}