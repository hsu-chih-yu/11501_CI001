#include <iostream>
#include <cmath>

using namespace std;

bool s(long long n){
    int k = round(sqrt(n));
    return (k * k == n);
}

int main(){
    int a, b;
    while(cin >> a >> b){
        int ans = 0;
        if(a == 0 && b == 0)break;
        for(int i = a; i <= b; i++){
            bool f = s(i);
            if(f) ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}
