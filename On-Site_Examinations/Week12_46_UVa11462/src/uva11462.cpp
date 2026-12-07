#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int c;
    while(cin >> c && c != 0){
        vector<int> a;
        for(int i = 0; i < c; i++){
            int n;
            cin >> n;
            a.push_back(n);
        }
        sort(a.begin(), a.end());
        for(int i = 0; i < c - 1; i++){
            cout << a[i] << " ";
        }
        cout << a[c-1] << "\n";
    }
    return 0;
}
