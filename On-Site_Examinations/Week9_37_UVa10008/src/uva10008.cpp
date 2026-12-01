#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    int c;
    int a[130] = {0};
    cin >> c;
    cin.ignore();
    while(c--){
        string s;
        getline(cin, s);

        for(char &c : s){
            if(isalpha(c)){
                c = toupper(c);
                a[c]++;
            }
        }
    }

    int m = 0;
    for(int i = 65; i <= 90; i++){
        if(m < a[i]){
            m = a[i];
        }
    }
    for(int i = m; i > 0; i--){
        for(int j = 65; j <= 90; j++){
            if(a[j] == i){
                char k = j;
                cout << k << " " << i << "\n";
            }
        }
    }
    return 0;
}
