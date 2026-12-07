#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int c;
    cin>>c;
    for(int i = 1; i <= c; i++){
        int n;
        cin >> n;
        int ansp = n / 2 +1;
        int a;
        for(int j = 1; j <= n; j++){
            int t;
            cin >>t;
            if(j == ansp) a = t;
        }
        cout << "Case " << i << ": " << a << "\n";
    }
    return 0;
}
