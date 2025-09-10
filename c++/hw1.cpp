#include<iostream>

using namespace std;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);

    int n, m;
    cin >> n >> m;

    int a[n];
    for (int i = 0; i < n; i++){
        cin >> a[i];
    }

    int num;
    char c[2];
    for(int i = 0; i < m; i++){
        cin >> num >> c[0];

        if(c[0]=='R'){
            if(num == n){
                a[num-1] += a[0]/2;
                a[0]  -= a[0]/2;
            }else{
                a[num-1] += a[num]/2;
                a[num]  -= a[num]/2;
            }
        }else if(c[0]=='L'){
            if(num == 1){
                a[0] += a[n-1]/2;
                a[n-1]  -= a[n-1]/2;
            }else{
                a[num-1] += a[num-2]/2;
                a[num-2] -= a[num-2]/2;
            }
        }
        cout << a[num-1] << "\n";
    }

    return 0;
}