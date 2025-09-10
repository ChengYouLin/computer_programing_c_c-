#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool subarr(const vector<int>& arr, int k, long long max){
	// 檢查是否可以將數組分成 k 個子陣列
	long long subArrNum = 0;
	long long currSum = 0;

	// 遍歷數組，計算當前子陣列的和
	for(int i = 0 ; i < arr.size() ; i++ ){
		
		// 如果當前子陣列的和加上當前元素大於最大值
		// 則需要開始新的子陣列
		// 並且子陣列數量加一
		// 如果子陣列數量已經達到 k，則返回 false
		// 否則將當前元素加入當前子陣列的和
		if(currSum + arr[i] > max){
			subArrNum++;
			if(subArrNum >= k) return false;
			currSum = arr[i];
		}else{
			currSum += arr[i];
		}
	}

	return true;
}

int main(){
    
	int n, k;
    cin >> n >> k;
    vector<int> arr(n);
   
	long long sum = 0;
	long long maxVal = 0;

	// 讀入數組並計算總和和最大值
	// 把該值當作他切分成自己一個陣列
	// 目標是找到最大值，最小陣列
    for (int i = 0; i < n; i++){
        cin >> arr[i];
		sum += arr[i];
		maxVal = max(maxVal, (long long)arr[i]);
    }

	// 設定答案的初始值為總和
	long long answer = sum;
   	long long left = maxVal;
	long long right = sum;

	// 二分搜尋法
	// 在 [maxVal, sum] 範圍內尋找最小的最大子陣列和

	while (right >= left){

		// 計算中間值
		long long mid = left + (right - left) / 2;

		// 檢查是否可以將數組分成 k 個子陣列
		// 使得每個子陣列的和不超過 mid
		// 如果可以，則更新答案並繼續在[左半邊]尋找更小的最大值
		// 如果不可以，則在右半邊尋找更大的最大值
		if(subarr(arr, k, mid)){
			answer = mid;
			right = mid - 1;
		}else{
			left = mid + 1;
		}

	}

    
    cout << answer << "\n";
    return 0;
}