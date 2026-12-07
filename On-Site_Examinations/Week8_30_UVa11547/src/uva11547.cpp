#include <iostream>

using namespace std;

int main(){
    int c;
    cin >> c;
    while(c--){
        long long n;
        cin >> n;
        n *= 567;
        n /= 9;
        n += 7492;
        n *= 235;
        n /= 47;
        n -= 498;
        if(n > -1 && n < 10){
            cout << "0\n";
            continue;
        }
        n /=10;
        n = n % 10;
        if(n <0) n *= -1;
        cout << n << "\n";
    }
    return 0;
}
