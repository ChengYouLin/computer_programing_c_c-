#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  int n, m;
  cin >> n >> m;

  vector<int> votes(m);
  for (int i = 0; i < m; ++i)
    cin >> votes[i];

  vector<int> compressed;
  sort(votes.begin(), votes.end());
  for (int i = 0; i < m; ++i)
    if (i == 0 || votes[i] != votes[i - 1])
      compressed.push_back(votes[i]);

  vector<int> count(compressed.size(), 0);
  for (int i = 0; i < m; ++i) {
    int idx = lower_bound(compressed.begin(), compressed.end(), votes[i]) -
              compressed.begin();
    cout << idx << "\n";
    count[idx]++;
  }
  
  int mx = 0;
  int id = 0;
  int tie = 0;
  vector<int> winners;
  for (int i = 0; i < count.size(); ++i) {
    if (count[i] > mx) {
      mx = count[i];
      id = compressed[i];
    } else if (count[i] == mx) {
      tie = 1;
    }
  }
  if (tie) {
    cout << "No winner.\n";

  } else {
    cout << id << "\n";
  }
}
