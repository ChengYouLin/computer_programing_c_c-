#include <iostream>
#include <vector>
using namespace std;

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];  // 要插入的元素
        int j = i - 1;

        // 將前面大於 key 的元素往右移動
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        // 插入 key 到正確的位置
        arr[j + 1] = key;

        // 印出每一步的結果（用來觀察排序過程）
        cout << "第 " << i << " 步: ";
        for (int x : arr) cout << x << " ";
        cout << endl;
    }
}

int main() {
    vector<int> data = {9, 5, 1, 4, 3};

    cout << "排序前: ";
    for (int x : data) cout << x << " ";
    cout << endl;

    insertionSort(data);

    cout << "排序後: ";
    for (int x : data) cout << x << " ";
    cout << endl;

    return 0;
}
