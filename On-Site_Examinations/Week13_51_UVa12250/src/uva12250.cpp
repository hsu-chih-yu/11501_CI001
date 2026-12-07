#include <iostream>

using namespace std;

int main()
{
    int c = 1;
    string s;
    while(cin >> s){
        if(s == "#"){
            break;
        }else if(s == "HELLO"){
            printf("Case %d: ENGLISH\n", c);
            c++;
        }else if(s == "BONJOUR"){
            printf("Case %d: FRENCH\n", c);
            c++;
        }else if(s == "CIAO"){
            printf("Case %d: ITALIAN\n", c);
            c++;
        }else if(s == "HOLA"){
            printf("Case %d: SPANISH\n", c);
            c++;
        }else if(s == "HALLO"){
            printf("Case %d: GERMAN\n", c);
            c++;
        }else if(s == "ZDRAVSTVUJTE"){
            printf("Case %d: RUSSIAN\n", c);
            c++;
        }else {
            printf("Case %d: UNKNOWN\n", c);
            c++;
        }
    }
    return 0;
}
