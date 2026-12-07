#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>
using namespace std;

int main()
{
    unordered_map<string, string> m;
    string s;
    while(getline(cin, s) && s != "\n"){
        int c = s.size();
        if(c == 0)break;
        stringstream ss;
        ss << s;
        string a, b;
        ss >> a;
        ss >> b;
        m.insert({b, a});
        //cout << a <<" " << b << endl;
    }
    while(cin >> s){
        if(m.count(s) > 0){
            cout << m[s] << "\n";
        }else{
            cout << "eh\n";
        }


    }
    return 0;
}
