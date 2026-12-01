#include <iostream>


using namespace std;

int gcd(int a, int b){
    while(a != 0){
        b = b % a;
        int t = b;
        b = a;
        a = t;
    }
    return b;
}

int main(){

    int n;
    int a[1000] = {0};
    int k[500][2];
    int c = 0;
    for(int i = 3; i <=100; i = i+2){
        bool f = false;
        for(int j = 3; j<i; j++){
            if(gcd(j, i) != 1){
                f = true;
                break;
            }
        }
        if(!f){
            a[i] = 1;
            if(a[i-2] == 1){
                k[c][0] = i-2;
                k[c][1] = i;
                c++;

            }
        }
    }
    while(cin >> n){
        cout << "(" << k[n-1][0] << ", " <<k[n-1][1] << ")\n";
    }

    return 0;
}
