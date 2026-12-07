#include <iostream>
#include <iomanip>
#include <map>
#include <string>
using namespace std;

int main()
{
    int c;
    cin >> c;
    string k;
    getline(cin, k);
    getline(cin, k);
    while(c--){
        map<string, float> m;
        string s;
        int nums = 0;
        while(getline(cin, s)){
            int c = s.size();
            if(c == 0)break;
            m[s]++;
            nums++;
        }
        for(auto& a : m){
            float ans = a.second / nums *100;
            cout << a.first << " " << fixed << setprecision(4) << ans << "\n";
        }
        cout << "\n";
    }

    return 0;
}
