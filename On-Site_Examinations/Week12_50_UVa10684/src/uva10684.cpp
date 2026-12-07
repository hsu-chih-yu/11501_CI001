#include <iostream>

using namespace std;

int main()
{
    int n;
    while(cin >> n && n > 0){
        int m = 0;
        int t = 0;
        for(int i = 0; i < n; i++){
            int k;
            cin >> k;
            t += k;
            if(t < 0) t = 0;
            if(m < t) m = t;
        }
        if(m <= 0){
            cout << "Losing streak.\n";
        }else{
            cout << "The maximum winning streak is " << m << ".\n";
        }
    }
    return 0;
}
