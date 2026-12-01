#include <iostream>

using namespace std;

int main(){
    int n, b, h, w;
    while(cin >> n >> b >> h >> w){
        long long mini = 500100;
        int week = w;
        while(h--){
            w = week;
            int cost;
            cin >> cost;
            while(w--){
                bool f = false;
                int p;
                cin >> p;
                if(p >= n){
                    int t = n * cost;
                    if(t <= b && t < mini){
                        mini = t;
                        f = 1;
                    }
                }
            }
        }
        if(mini == 500100){
            cout << "stay home\n";
        }else{
            cout << mini << "\n";
        }
    }
    return 0;
}
