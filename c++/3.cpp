#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

bool subArray(vector<int> arr, int k, long long max){
	int subArrNum = 1;
	long long currSum = 0;
//	cout << "max : " << max << endl;
	for(int i = 0 ; i < arr.size() ; i++){
		if(currSum + arr[i] > max){
			subArrNum++;
			currSum = arr[i];
			cout << currSum << endl;
			if(subArrNum > k ) return false;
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

	int sum = 0;
	long long maxNum = 0;
	for(int i = 0; i < n; i++){
		cin >> arr[i];
		sum += arr[i];
		maxNum = max(maxNum,(long long)arr[i]);
	}

	// 元素最小的最大值會是讓這串數列的最大值為一個subarr
	// 所以把ok 設定為目前的最大值（把他當作一個subarr）
	// ng 尾端值就是總和. 答案預設總為總和
	int ok = maxNum;
	int ng = sum;
	int result = sum;

	while(ok < ng){
		long long mid = ok + (ng - ok) / 2;
//		cout << mid << "left: " << ok << "right: "<< ng << "result: "<< result<< endl;
		if(subArray(arr, k, mid)){
			if(result > mid){
				result = mid;
			} result = mid;
			ng = mid - 1;	
		}else{
			ok = mid + 1;
		}
	}

	cout << result << endl;
	return 0;
}
