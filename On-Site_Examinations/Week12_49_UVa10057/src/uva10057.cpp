#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int n;
    while(cin >> n){
        vector<int> s;
        for(int i = 0; i < n; i++){
            int t;
            cin >> t;
            s.push_back(t);
        }
        sort(s.begin(), s.end());
        int lo = s[(n - 1) / 2];
        int hi = s[n / 2];
        int total = 0;
        for(int i = 0; i < n; i++){
            if(s[i] >= lo && s[i] <= hi){
                total++;
            }
        }
        int thr = hi - lo + 1;
        cout << lo << " " << total << " " << thr << "\n";
    }
    return 0;
}
