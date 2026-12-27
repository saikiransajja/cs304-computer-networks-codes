#include <iostream>
using namespace std;

bool check(string s)
{
    char ch = s[0];
    if (s.empty())
        return true;
    if (ch != 'a')
        return false;
    else if(ch=='a'){
        if (s.size()>=3&&s.substr(1, 2) == "bb")
            return check(s.substr(3));
        else
            return check(s.substr(1));
    }
    return false;
}
int main()
{
    string s;
    cin >> s;
    bool ans = check(s);
    if (ans)
        cout << "true";
    else
        cout << "false";
}