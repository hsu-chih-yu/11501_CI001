#include <iostream>


using namespace std;

int main(){

    int n;
    int a[1010] = {};
    while(cin >> n){
        for(int i = 0; i < n; i++){
            cin >> a[i];
        }
        int ans = 0;
        for(int i = 0; i < n - 1; i++){
            for(int j = 0; j < n - i - 1;j++){
                if(a[j] > a[j+1]){
                    int t = a[j];
                    a[j] = a[j+1];
                    a[j+1] = t;
                    ans++;
                }
            }
        }
        cout << "Minimum exchange operations : " << ans << "\n";
    }
    return 0;
}
