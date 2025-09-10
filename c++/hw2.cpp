#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

bool compare(const vector<int> &a, const vector<int> &b) { return a[0] < b[0]; }

int main() {
  int m;
  cin >> m;

  vector<vector<int> > votes(m, vector<int>(2));
  for (int i = 0; i < m; ++i) {
    cin >> votes[i][0];
    votes[i][1] = i;
  }

  stable_sort(votes.begin(), votes.end(), compare);

  for (int i = 0; i < m; i++) {
    cout << votes[i][0] << " " << votes[i][1] << "\n";
  }

  int minLen = m + 1;

  for (int i = 1; i < m; ++i){
    if (votes[i][0] == votes[i - 1][0]) {
      int tenp = votes[i][1] - votes[i - 1][1] + 1;
      cout << tenp << "\n";
      minLen = min(minLen, tenp);
    }
}


  if (minLen == m + 1)
    cout << "-1" << endl;
  else
    cout << minLen << endl;

  /*
    bool haveSubset = false;

    vector<int> count(compressed.size(), 0);
    for (int i = 0; i < m; ++i) {
      int idx = lower_bound(compressed.begin(), compressed.end(), votes[i][0]) -
                compressed.begin();
      if(idx > 1){
          haveSubset = true;
      }
      cout << idx << "\n";
      count[idx]++;
    }

    if(haveSubset == false){
        cout << "-1";
      }else{
          cout << "1";
      }
  */
  return 0;
}