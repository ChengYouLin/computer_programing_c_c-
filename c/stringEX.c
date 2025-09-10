# include "stdio.h"
# include "stdlib.h"
# include "string.h"
# include "math.h"
# include "ctype.h"

# define maxLen 1000000


int main(){

    // 初始化自定義排序編號
    char customOrder[128] = {0};

    char s[maxLen] = {'\0' }; // 主字串初始化為空

    int n; // 操作數量

    char holder[1000000]; // 暫存字串

    if(fgets(holder, 1000000, stdin)){
        sscanf(holder, "%d", &n);
    }

    for(int i = 0; i < n; i++){

        fgets(holder, 1000000, stdin);
        
        // 抓取操作名稱
        char operName[20];
        sscanf(holder, "%s", operName);

        char info[1000001];
        int infoNum;

        // 判斷是什麼操作
        if(strcmp(operName, "append") == 0){
            
            char *start = strchr(holder + 7, '"');
            
            if (start != NULL) {
                start++; 
                char *end = strchr(start, '"');
                
                if (end != NULL) {
                    *end = '\0'; 
                strcpy(info, start); 
                strcat(s, info);
                }  
            }

        }else if(strcmp(operName, "backspace") == 0){
            sscanf(holder + 10 , "%d", &infoNum);

            size_t len = strlen(s);
            if (infoNum >= len) {
                s[0] = '\0'; // 如果清除的字元大於字串長度，則清空字串
            } else {
                s[len - infoNum] = '\0';
            }

        }else if(strcmp(operName, "toupper") == 0){
            char *ptr = s;
            while(*ptr){
                *ptr = toupper(*ptr);
                ptr++;
            }

        }else if(strcmp(operName, "tolower") == 0){
            char *ptr = s;
            while(*ptr){
                *ptr = tolower(*ptr);
                ptr++;
            }

        }else if(strcmp(operName, "print") == 0){
            printf("\"%s\"\n", s);

        }else if(strcmp(operName, "count") == 0){
            char *start = strchr(holder + 6, '"');
            
            if (start != NULL) {
                start++; 
                char *end = strchr(start, '"');
                
                if (end != NULL) {
                    *end = '\0'; 
                strcpy(info, start); 
                }  
            }

            int count = 0;
            const char *pos = s;
            while ((pos = strstr(pos, info)) != NULL) {
                count++;
                pos++;
            }

            printf("%d\n", count);

        }else if(strcmp(operName, "compare") == 0){
            
            char *start = strchr(holder + 8, '"');
            
            if (start != NULL) {
                start++; 
                char *end = strchr(start, '"');
                
                if (end != NULL) {
                    *end = '\0'; 
                strcpy(info, start); 
                }  
            }

            const char *str = s;
            const char *other = info;
            
        }else if(strcmp(operName, "swap") == 0){
            char info2[1000001];
            sscanf(holder + 5, "\'%s\' \'%s\'", info, info2);

            char *start = strchr(holder + 5, '\'');
            if(start != NULL){
                start++;
                char *end = strchr(start, '\'');
                if(end != NULL){
                    *end = '\0';
                    strcpy(info, start);
                }
                
                char *start2 = strchr(end + 1, '\'');
                if (start2 != NULL) {
                    start2++;  // 跳過第二個單引號
                    char *end2 = strchr(start2, '\'');  // 找到第二對單引號的結尾
                    if (end2 != NULL) {
                        *end2 = '\0';  // 結束第二段字串
                        strcpy(info2, start2);  // 將第二對單引號內的內容存入 info2
                    }
                }
            }
            int temp = customOrder[(unsigned)info[0]];
            customOrder[(unsigned)info[0]] = customOrder[(unsigned)info2[0]];
            customOrder[(unsigned)info2[0]] = temp;


        }

    }

}