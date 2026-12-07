#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    string s;

    while(getline(cin,s)){
        int ans = 0;
        bool f = false;
        for(char &c : s){
            if(!f && isalpha(c)){
                f = true;
                ans++;
            }else if(f && !isalpha(c)){
                f = false;
            }
        }
        cout << ans << endl;
    }
    return 0;
}
