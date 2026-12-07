#include <iostream>
#include <unordered_set>
#include <string>
#include <sstream>
using namespace std;

int main()
{
    string s;
    while(getline(cin, s)){
        unordered_set<int> a;
        unordered_set<int> b;
        stringstream ss;
        ss << s;
        int n;
        while(ss >> n){
            a.insert(n);
        }
        getline(cin, s);
        stringstream sss;
        sss << s;
        while(sss >> n){
            b.insert(n);
        }
        bool f = false;
        unordered_set<int> a1(a.begin(), a.end());
        //cout << b.size() << endl << a.size() << endl;


        for(int x : a1){
            if(b.count(x) > 0){
                b.erase(x);
                a.erase(x);
                f = true;
            }
        }
        int s1 = a.size();
        int s2 = b.size();
        if(s1 == 0 && s2 == 0){
            cout << "A equals B\n";
        }else if(s1 == 0 && s2 != 0){
            cout << "A is a proper subset of B\n";
        }else if(s1 != 0 && s2 == 0){
            cout << "B is a proper subset of A\n";
        }else if(!f){
            cout << "A and B are disjoint\n";
        }else{
            cout << "I'm confused!\n";
        }
    }

    return 0;
}
