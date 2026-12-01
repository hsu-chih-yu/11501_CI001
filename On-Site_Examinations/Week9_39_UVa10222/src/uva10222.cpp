#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    // 鍵盤由左到右、由上到下的順序，注意 ']' 後面還有 '\'
    string key = "`1234567890-=qwertyuiop[]\\asdfghjkl;'zxcvbnm,./";
    string s;
    while(getline(cin, s)){
        for(char c : s){
            char lc = tolower(c);
            size_t p = key.find(lc);
            if(p != string::npos && p >= 2){
                cout << key[p - 2];
            }else{
                cout << c;   // 空白或其他不在表中的字元原樣輸出
            }
        }
        cout << "\n";
    }
    return 0;
}
