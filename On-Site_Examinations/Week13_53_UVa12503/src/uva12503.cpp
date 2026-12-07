#include <iostream>

using namespace std;

int main()
{
    int cases;
    cin >> cases;
    while(cases--){
        int x = 0;
        int a[120] = {};
        int n;
        cin >> n;
        cin.ignore();
        for(int i = 1; i <= n; i++){
            string s;
            cin >> s;
            if(s == "LEFT"){
                a[i]= -1;
                x -= 1;
            }else if(s == "RIGHT"){
                a[i] = -2;
                x += 1;
            }else{
                cin >> s;
                int k;
                cin >> k;
                if(a[k] == -1){
                    x -= 1;
                }else{
                    x += 1;
                }
                a[i] = a[k];
            }
        }
        cout << x << "\n";
    }
    return 0;
}
