#include <iostream>
#include <string>

using namespace std;

int main()
{
    string s;
    getline(cin, s);
    while(getline(cin, s)){
        if(s == "| o   .  o|"){
            cout << "A";
        }else if(s == "|  o  .   |"){
            cout << " ";
        }else if(s == "| ooo .  o|"){
            cout << "q";
        }else if(s == "| ooo .o o|"){
            cout << "u";
        }else if(s == "| oo o.  o|"){
            cout << "i";
        }else if(s == "| oo  . oo|"){
            cout << "c";
        }else if(s == "| oo o. oo|"){
            cout << "k";
        }else if(s == "| oo  . o |"){
            cout << "b";
        }else if(s == "| ooo . o |"){
            cout << "r";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| ooo .ooo|"){
            cout << "w";
        }else if(s == "| oo o.oo |"){
            cout << "n";
        }else if(s == "| oo  .oo |"){
            cout << "f";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| oooo.   |"){
            cout << "x";
        }else if(s == "| oo o. o |"){
            cout << "j";
        }else if(s == "| ooo .o o|"){
            cout << "u";
        }else if(s == "| oo o.o o|"){
            cout << "m";
        }else if(s == "| ooo .   |"){
            cout << "p";
        }else if(s == "| ooo . oo|"){
            cout << "s";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| ooo .oo |"){
            cout << "v";
        }else if(s == "| oo  .o o|"){
            cout << "e";
        }else if(s == "| ooo . o |"){
            cout << "r";
        }else if(s == "| ooo .o  |"){
            cout << "t";
        }else if(s == "| oo o.   |"){
            cout << "h";
        }else if(s == "| oo .o o |"){
            cout << "e";
        }else if(s == "| oo o.o  |"){
            cout << "l";
        }else if(s == "| oo  .  o|"){
            cout << "a";
        }else if(s == "| oooo. o |"){
            cout << "z";
        }else if(s == "| oooo.  o|"){
            cout << "y";
        }else if(s == "| oo  .o  |"){
            cout << "d";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| oo  .ooo|"){
            cout << "g";
        }else if(s == "|  o o.oo |"){
            cout << ".";
        }else if(s == "|    o. o |"){
            cout << "\n";
        }else if(s == "___________"){
            break;
        }
    }
    return 0;
}
