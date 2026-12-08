#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

string password;

string goBack(ll pos, ll length, bool dir=true){
    if (pos + length < 16000000) {
        string sol = password.substr(pos-1, length);
        if (!dir) reverse(sol.begin(), sol.end());
        return sol;
    }

    ll L = 8, step=0;
    while (L < pos){
        step++;
        L += step;
    }
    ll ant = L - step;

    if (ant <= pos && pos + length <= L){
        return goBack(step+step-(pos-ant), length, !dir);
    }
    cout << "bad luck\n";
}

int main(){

    string seed = "gwcsktvn";
    int start = 1573;
    int length = 16;
    //string seed = "abcde";
    //int start = 60;
    //int length = 8;
    
    int step=1;
    password = seed;
    while (password.size() < 16000000){
        string toAdd = password.substr(step-1, step);
        reverse(toAdd.begin(), toAdd.end());
        password += toAdd;
        step++;
    }

    cout << password.substr(start-1, length) << "\n";

    cout << goBack(100000000000000LL+start, length) << "\n";

    return 0;
}