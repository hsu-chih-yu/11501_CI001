#include <iostream>
#include <string>
using namespace std;

int main()
{

    string s;
    while(getline(cin, s)){
        int a[130] = {};


        for(char &c : s){

            a[c]++;

        }
        int m = 0;
        for(int i = 30; i <= 128; i++){
            if(m < a[i]){
                m = i;
            }
        }

        for(int i = 1; i <= m; i++){
            for(int j = 128; j > 30; j--){
                if(a[j] == i){
                    cout << j << " " << i << "\n";
                }
            }
        }
        cout << "\n";
    }



    return 0;
}
