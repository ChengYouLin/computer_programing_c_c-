#include <stdio.h>

int main() {
    int row = 0, col = 0;
    scanf("%d %d", &row, &col);

    int matrix[row][col];

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    int changeElementRow, changeElementCol, elementValue;
    int rotate = 0, totalRotate = 4;
    int type;

    scanf("%d", &type);
    switch(type){
        case 0:
            scanf("%d %d %d", &changeElementRow, &changeElementCol, &elementValue);
            matrix[changeElementRow - 1][changeElementCol - 1] = elementValue;
            break;
        case 1:
            scanf("%d", &rotate);
            totalRotate = (rotate + totalRotate) % 4;
            break;
        case 2:
            scanf("%d", &rotate);
            rotate = rotate % 4;
            switch (rotate){
                case 1:
                    totalRotate = (totalRotate + 3) % 4;
                    break;
                case 2:
                    totalRotate = (totalRotate + 2) % 4;
                    break;
                case 3:
                    totalRotate = (totalRotate + 1) % 4;
                    break;
            }
            break;
    }

    scanf("%d", &type);
    switch(type){
        case 0:
            scanf("%d %d %d", &changeElementRow, &changeElementCol, &elementValue);
            matrix[changeElementRow - 1][changeElementCol - 1] = elementValue;
            break;
        case 1:
            scanf("%d", &rotate);
            totalRotate = (rotate + totalRotate) % 4;
            break;
        case 2:
            scanf("%d", &rotate);
            rotate = rotate % 4;
            switch (rotate){
                case 1:
                    totalRotate = (totalRotate + 3) % 4;
                    break;
                case 2:
                    totalRotate = (totalRotate + 2) % 4;
                    break;
                case 3:
                    totalRotate = (totalRotate + 1) % 4;
                    break;
            }
            break;
    }

    scanf("%d", &type);
    switch(type){
        case 0:
            scanf("%d %d %d", &changeElementRow, &changeElementCol, &elementValue);
            matrix[changeElementRow - 1][changeElementCol - 1] = elementValue;
            break;
        case 1:
            scanf("%d", &rotate);
            totalRotate = (rotate + totalRotate) % 4;
            break;
        case 2:
            scanf("%d", &rotate);
            rotate = rotate % 4;
            switch (rotate){
                case 1:
                    totalRotate = (totalRotate + 3) % 4;
                    break;
                case 2:
                    totalRotate = (totalRotate + 2) % 4;
                    break;
                case 3:
                    totalRotate = (totalRotate + 1) % 4;
                    break;
            }
            break;
    }

    int newRow = 0, newCol = 0;

    switch (totalRotate){
        case 1:
            newRow = col - 1;
            newCol = row - 1;
            break;
        case 2:
            newRow = row - 1;
            newCol = col - 1;
            break;
        case 3:
            newRow = col - 1;
            newCol = row - 1;
            break;
        default:
            newRow = row;
            newCol = col;
            break;
    }

    int newMatrix[newRow + 1][newCol + 1];


    for (int i = 0; i < newRow; i++) {
        for (int j = 0; j < newCol; j++) {
            newMatrix[i][j] = 0;
        }
    }

    switch (totalRotate){
        case 1:
            newRow = 0;
            for (int i = 0; i < row; i++) {
                for (int j = 0; j < col; j++) {        
                    newMatrix[newRow][newCol] = matrix[i][j];

                    newRow++;
                }
                newCol--;
                newRow = 0;
            }

            newRow = col;
            newCol = row;

            break;

        case 2:
            for (int i = 0; i < row; i++) {
                newCol = col - 1;
                for (int j = 0; j < col; j++) {        
                    newMatrix[newRow][newCol] = matrix[i][j];
                    newCol--;
                }
                newRow--;
            }

            newRow = row;
            newCol = col;

            break;
        
        case 3:
            newCol = 0;
            for (int i = 0; i < row; i++) {
                for (int j = 0; j < col; j++) {        
                    newMatrix[newRow][newCol] = matrix[i][j];
                    newRow--;
                }
                newRow = row - 1;
                newCol++;
            }

            newRow = col;
            newCol = row;

            break;
        
        default:
            newCol = 0;
            newRow = 0;
            for (int i = 0; i < row; i++) {
                for (int j = 0; j < col; j++) {        
                    newMatrix[newRow][newCol] = matrix[i][j];
                    newCol++;
                }
                newRow++;
                newCol = 0;
            }
            newRow = row;
            newCol = col;

            break;

    }



    for (int i = 0; i < newRow; i++) {
        for (int j = 0; j < newCol; j++) {
            printf("%d ", newMatrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}

