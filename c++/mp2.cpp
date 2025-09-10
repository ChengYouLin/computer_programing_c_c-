#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> arr = {2, 4, 8, 6}; // OK in C++11+
    for (int x : arr)
        cout << x << " ";
    return 0;
}
