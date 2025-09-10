#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool compare(int a, int b){
	return a > b;
}

int main(){

	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	
	cin >> n >> m;

	vector<int> vol(n);
	for(int i = 0; i < n; i++){
		cin >> vol[i];
	}

	vector<int> shirt(m);
	for(int i = 0; i < m; i++){
		cin >> shirt[i];
	}

	sort(vol.begin(), vol.end(), compare);
	sort(shirt.begin(), shirt.end(), compare);

	int fit = 0;
	int index = 0;
	for(int i = 0;  i < n; i++){
		if(shirt[index] >= vol[i]){
			fit++;
			index++;
		}
	}

	cout << fit << endl;
    // sort(ALL(acts), [](auto &a, auto &b){return a.S < b.S;});
    // {{2, 4}, {6, 9}, {1, 10}, {5, 12}, {17, 20}, {14, 21}, {18, 25}}
    // int cnt = 0, ed = 0;
    // for(auto &p: acts){
    //    if(p.F >= ed){cnt++; ed = p.S;}
    //}
    //cout << "Maximum activities: " << cnt << endl;
    
	return 0;
}
