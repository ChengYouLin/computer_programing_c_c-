#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool subarr(const vector<int>& arr, int k, int max){
	int subArrNum = 0;
	int currSum = 0;

	for(int i ; i < arr.size() ; i++ ){
		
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
   
	int sum = 0;
	int maxVal = 0;

    for (int i = 0; i < n; i++){
        cin >> arr[i];
		sum += arr[i];
		maxVal = max(maxVal, (int)arr[i]);
    }

	int answer = sum;
   	int left = maxVal;
	int right = sum;

	while (sum > left){

		int mid = left + (right - left) / 2;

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
