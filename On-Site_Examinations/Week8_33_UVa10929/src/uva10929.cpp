#include <iostream>
#include <string>

using namespace std;

int main(){
    char c;
    while(cin >> c && c != '0'){
        int a = c - '0';
        string s ="";
        if(c != '\n')s += c;
        int b = 0;
        int t = -1;
        c = getchar();
        if(c != '\n')s += c;
        while(c != '\n'){
            if(t > 0){
                a += c - '0';
                t *= -1;
            }else{
                b += c - '0';
                t *= -1;
            }
            c = getchar();
            if(c != '\n')s += c;
        }
        int ans = b - a;
        if(ans % 11 == 0){
            cout << s << " is a multiple of 11.\n";
        }else{
            cout << s <<" is not a multiple of 11.\n";

        }
    }

    return 0;
}
