#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    int cases = 1;
    //cout<< "\\\"";
    //printf("\\\\\n");
    while(cin >> n && n != 0){
        cin.ignore();
        printf("Case %d: \n#include<string.h>\n#include<stdio.h>\nint main()\n{\n", cases);
        while(n --){
            string s;
            getline(cin,s);
            string a = "";
            printf("printf(\"");
            for(char c: s){
                if(c == '"'){
                    cout<< "\\\"";
                }else if(c == '\\'){
                    cout<< "\\\\";
                }else{
                    cout << c;
                }

            }
            cout << "\\" << "n\");\n";
        }
        printf("printf(\"\\");
        printf("n\");\nreturn 0;\n}\n");
        cases++;
    }
    return 0;
}
