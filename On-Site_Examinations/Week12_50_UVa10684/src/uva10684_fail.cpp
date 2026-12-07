#include <iostream>
#include <set>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
    int n;
    while(cin >> n && n > 0){
        int m = -1;
        int t = -1;
        for(int i = 0; i < n; i++){
            int k;
            cin >> k;
            if(k > 0){
                if(t == -1){
                    t = k;
                }else{
                    t += k;
                }
                if(m < t) m = t;
            }else{
                if(t > 0){
                    if(m < t) m = t;
                    t = -1;
                }
            }
        }
        if(m <= 0){
            cout << "Losing streak.\n";
        }else{
            cout << "The maximum winning streak is " << m << ".\n";
        }
    }
    return 0;
}
