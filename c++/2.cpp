#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
  int n, m;
  cin >> m;

  vector<int> votes(m);
  for (int i = 0; i < m; ++i)
    cin >> votes[i];

  unordered_map<int, int> lastIndex; 
  int minLen = votes.size() + 1; 

  for (int i = 0; i < votes.size(); ++i) {
    if (lastIndex.find(votes[i]) != lastIndex.end()) {
      int len = i - lastIndex[votes[i]] + 1;
      minLen = min(minLen, len);
    }
    lastIndex[votes[i]] = i;
  }

  if(minLen == votes.size() + 1)
    cout << -1 << endl;
  else
    cout << minLen << endl;

  return 0;
}