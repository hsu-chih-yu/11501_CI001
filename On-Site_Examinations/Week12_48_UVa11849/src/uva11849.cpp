#include <iostream>
#include <set>

using namespace std;

int main()
{
    int a, b;
    while(cin >> a >> b){
        set<int> s;
        if(a == 0 && b ==0)break;
        for(int i = 0; i < a; i++){
            int n;
            cin >> n;
            s.insert(n);
        }
        int ans = 0;
        for(int i = 0; i < b; i++){
            int n;
            cin >> n;
            if(s.count(n))ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}
