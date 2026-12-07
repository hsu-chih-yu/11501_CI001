#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
    float n;
    while(cin >> n){
        vector<int> s;
        float sum = 0;
        for(int i = 0; i < n; i++){
            int t;
            cin >> t;
            s.push_back(t);
            sum += t;
        }
        float a;
        a = sum / n;
        int thr = 1;
       
        a = floor(a);
        int total = 0;
        for(int i =0; i < n; i++){
            if(s[i] == a){
                total++;
            }
        }
        cout << a << " " << total << " " << thr << "\n";
    }
    return 0;
}
