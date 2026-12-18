// Big integers stored as decimal strings
// normalize (strip leading zeros), add, subtract (a >= b), multiply, divide by
// a long long, and mod by a long long. Everything is schoolbook arithmetic on
// digits, so numbers of any length fit.
// Complexity: O(len) for add/sub/mod/div, O(len(a)*len(b)) for multiply.
// Source: Notion note "Handling String (Big int) Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()

string normalize(string s)
{
    int i = 0;
    while(i < (int)s.size() && s[i] == '0')
        i++;

    if(i == s.size())
        return "0";

    return s.substr(i);
}

string addString(string a, string b)
{
    reverse(all(a));
    reverse(all(b));

    string res;
    int carry = 0;

    int n = max(a.size(), b.size());

    for(int i = 0; i < n; i++)
    {
        int cur = carry;

        if(i < a.size())
            cur += a[i]-'0';

        if(i < b.size())
            cur += b[i]-'0';

        res += char(cur % 10 + '0');
        carry = cur / 10;
    }

    if(carry)
        res += char(carry + '0');

    reverse(all(res));
    
    return normalize(res);
}

string mulString(string a, string b)
{
    if(a=="0" || b=="0")
        return "0";

    vector<int> res(a.size()+b.size());

    reverse(all(a));
    reverse(all(b));

    for(int i=0;i<a.size();i++)
    {
        for(int j=0;j<b.size();j++)
        {
            res[i+j]+=(a[i]-'0')*(b[j]-'0');

            res[i+j+1]+=res[i+j]/10;
            res[i+j]%=10;
        }
    }

    while(res.size()>1 && res.back()==0)
        res.pop_back();

    string ans;

    for(int x:res)
        ans+=char(x+'0');

    reverse(all(ans));

    return ans;
}

long long modString(string a, long long m)
{
    long long ans = 0;

    for(char c:a)
    {
        ans = (ans*10 + c-'0')%m;
    }

    return ans;
}

string divString(string a, long long b)
{
    string ans;

    long long cur = 0;

    for(char c:a)
    {
        cur = cur*10 + c-'0';

        ans += char(cur/b+'0');

        cur %= b;
    }

    return normalize(ans);
}

// a >= b
string subString(string a, string b)
{
    reverse(all(a));
    reverse(all(b));

    string res;
    int borrow = 0;

    for(int i = 0; i < a.size(); i++)
    {
        int cur = a[i]-'0'-borrow;

        if(i < b.size())
            cur -= b[i]-'0';

        if(cur < 0)
        {
            cur += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        res += char(cur+'0');
    }

    while(res.size()>1 && res.back()=='0')
        res.pop_back();

    reverse(all(res));

    return normalize(res);
}
