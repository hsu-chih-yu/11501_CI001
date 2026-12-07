#include <iostream>

using namespace std;

int main()
{
    int n;
    cin >> n;
    long long c = 0;
    while(n --){
        string s;
        cin >> s;
        if(s == "donate"){
            long long k;
            cin >> k;
            c += k;
        }else if(s == "report"){
            cout << c << "\n";
        }
    }
    return 0;
}
