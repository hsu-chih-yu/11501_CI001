#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    string a = "1234567890-=qwertyuiop[]asdfghjkl;'zxcvbnm,./";
    string A = "1234567890-=QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./";
    string s;
    getline(cin, s);
    for(char &c : s){
        bool f = false;
        if(c == ' '){
            cout << " ";
            continue;
        }
        for(int i = 0; i <=44; i++){
            if(a[i] == c){
                cout << a[i-2];
                f = true;

            }
        }
        if(!f){
            for(int i = 0; i <=44; i++){
                if(A[i] == c){
                    cout << a[i-2];
                }
            }
        }
    }
  cout << endl;
    return 0;
}
