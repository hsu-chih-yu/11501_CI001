#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

int main()
{
    int c;
    cin >> c;
    while(c--){
        vector<int> a;
        int n;
        cin >> n;

        for(int i = 0; i < n; i++){
            int b;
            cin >> b;
            a.push_back(b);
        }
        sort(a.begin(), a.end());
        int m = a[n / 2];
        long long d = 0;
        for(int i = 0; i < n; i++){
            d += abs(a[i] - m);
        }
        cout << d << "\n";
    }
    return 0;
}
