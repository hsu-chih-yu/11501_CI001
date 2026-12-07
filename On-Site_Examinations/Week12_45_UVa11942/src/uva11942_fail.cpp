#include <iostream>
#include <vector>
#include <sstream>
#include <string>

using namespace std;

int main()
{
    int c;
    cin>>c;
    cout << "Lumberjacks:\n";
    cin.ignore();
    for(int i = 1; i <= c; i++){
        string a;
        getline(cin, a);
        stringstream s;
        s << a;
        int n;
        int p = -1;
        s >> p;
        vector<int> arr;
        while(s >> n){
            arr.push_back(n);
        }
        int len = arr.size();
        bool f = true, fs = true;
        for(int i = 1; i < len; i++){
            if(arr[i] > arr[i - 1]){
                f = false;
                break;
            }
        }
        for(int i = 1; i < len; i++){
            if(arr[i] < arr[i - 1]){
                fs = false;
                break;
            }
        }
        if(f | fs){
            cout << "Ordered\n";
        }else{
            cout << "Unordered\n";
        }
    }
    return 0;
}
