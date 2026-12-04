#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;

int main(){
    freopen("in02.txt", "r", stdin);

    string program;
    cin >> program;

    string pat = "roygbvroygbv";

    int pos = 0;
    long long sol = 0;
    for (char x : program){
        int prev = pos;
        pos++;
        for (; pat[pos] != x; pos++);
        sol += pos-prev;
        pos = pos%6;
    }

    cout << sol << "\n";

    return 0;
}