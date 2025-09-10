#include <iostream>
#include <ostream>
#include <vector>
using namespace std;

int main() {
    vector<int> A;
    A.push_back(1);
    A.push_back(2);
    A.push_back(3);
    int n = A.size();

    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            cout << "Subarray: ";
            for (int k = i; k <= j; ++k) {
                cout << A[k] << " ";
            }
            cout << endl;
        }
    }

    cout << endl;
    
    for (int mask = 0; mask < (1 << n); ++mask) {
        cout << "Subset: ";
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                cout << A[i] << " ";
            }
        }
        cout << endl;
    }
    return 0;
}
