#include "stdio.h"

int main(){

    int  n , q;
    scanf("%d %d", &n, &q);

    int matrix[n][n];

    for (int i = 0; i < n ; i++){
        for (int j = 0; j < n; j++){
            scanf("%d", &matrix[i][j]);
        }
    }

    int totalRotate = 1000;
    int newMatrix[n][n];

    for(int i = 0; i < q; i++){
        
        int type = 0;
        scanf("%d", &type);
        int changeElementRow = 0, changeElementCol = 0, elementValue = 0;
        int rotate = 0;
        totalRotate = 1000;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
            newMatrix[i][j] = 0;
            }
        }
        
        switch(type){
            case 0:
                scanf("%d %d %d", &changeElementRow, &changeElementCol, &elementValue);
                matrix[changeElementRow - 1][changeElementCol - 1] = elementValue;
                break;
            
            case 1:
                scanf("%d", &rotate);
                totalRotate = (rotate + totalRotate) % 4;
                
                switch(totalRotate){
                    case 1:
                        for(int i = 0; i < n; i++){
                            int k = 0;
                            for(int j = 0; j < n; j++){
                                newMatrix[k][n - i - 1] = matrix[i][j];
                                k++;
                            }
                        }
                        break;
                    case 2:
                        for(int i = 0; i < n; i++){
                            for(int j = 0; j < n; j++){
                                newMatrix[n - i - 1][n - j - 1] = matrix[i][j];
                            }
                        }
                        break;
                    case 3:
                        for(int i = 0; i < n; i++){
                            int k = n - 1;
                            for(int j = 0; j < n; j++){
                                newMatrix[k][i] = matrix[i][j];
                                k--;
                            }

                        }
                        break;
                    default:
                        for(int i = 0; i < n; i++){
                            for(int j = 0; j < n; j++){
                                newMatrix[i][j] = matrix[i][j];
                            }
                        }
                        break;
                }
                for(int i = 0; i < n; i++){
                    for(int j = 0; j < n; j++){
                        matrix[i][j] = newMatrix[i][j];
                    }
                }
        
                break;

            case 2:
                scanf("%d", &rotate);
                totalRotate = (totalRotate - rotate) % 4;

                switch(totalRotate){
                    case 1:
                        for(int i = 0; i < n; i++){
                            int k = 0;
                            for(int j = 0; j < n; j++){
                                newMatrix[k][n - i - 1] = matrix[i][j];
                                k++;
                            }
                        }
                        break;
                    case 2:
                        for(int i = 0; i < n; i++){
                            for(int j = 0; j < n; j++){
                                newMatrix[n - i - 1][n - j - 1] = matrix[i][j];
                            }
                        }
                        break;
                    case 3:
                        for(int i = 0; i < n; i++){
                            int k = n - 1;
                            for(int j = 0; j < n; j++){
                                newMatrix[k][i] = matrix[i][j];
                                k--;
                            }

                        }
                        break;
                    default:
                        for(int i = 0; i < n; i++){
                            for(int j = 0; j < n; j++){
                                newMatrix[i][j] = matrix[i][j];
                            }
                        }
                        break;
                }
                for(int i = 0; i < n; i++){
                    for(int j = 0; j < n; j++){
                        matrix[i][j] = newMatrix[i][j];
                    }
                }

                break;
            
            default:
                break;
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n - 1; j++){
            printf("%d ", matrix[i][j]);
        }
        printf("%d\n", matrix[i][n - 1]);
    }

    return 0;
}