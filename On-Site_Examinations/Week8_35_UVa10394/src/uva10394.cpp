#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 20000000;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 埃拉托斯特尼篩法：isComposite[i] = true 代表 i 不是質數
    vector<bool> isComposite(MAXN + 1, false);
    isComposite[0] = isComposite[1] = true;
    for(long long i = 2; i * i <= MAXN; i++){
        if(!isComposite[i]){
            for(long long j = i * i; j <= MAXN; j += i){
                isComposite[j] = true;
            }
        }
    }

    // 依序收集前 100000 組孿生質數 (p, p + 2)
    vector<int> twin;
    for(int i = 3; i + 2 <= MAXN && twin.size() < 100000; i += 2){
        if(!isComposite[i] && !isComposite[i + 2]){
            twin.push_back(i);
        }
    }

    int n;
    while(cin >> n){
        cout << "(" << twin[n - 1] << ", " << twin[n - 1] + 2 << ")\n";
    }
    return 0;
}
