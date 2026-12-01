#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s;
    while(getline(cin, s)){
        int a[30][30] = {};
        for(char &c : s){
            a[c - 'a'][0] += 1;
        }
        getline(cin, s);
        for(char &c : s){
            a[c - 'a'][1] += 1;
        }
        for(int i = 0; i <= 26; i++){
            if(a[i][0] > 0 && a[i][1] > 0){
                char k = 'a'+i;
                while(a[i][0] > 0 && a[i][1] > 0){
                cout << k;
                a[i][0]--;
                a[i][1]--;
                }
            }
        }
        cout << '\n';
    }

    return 0;
}
