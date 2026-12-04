#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;

string pat = "roygbvroygbv";
long long fn(string program){

    int pos = 0;
    long long sol = 0;
    for (char x : program){
        int prev = pos;
        pos++;
        for (; pat[pos] != x; pos++);
        sol += pos-prev;
        pos = pos%6;
    }

    return sol;
}

int main(){
    freopen("in02.txt", "r", stdin);

    string uniq;    
    string program;
    cin >> program;

    vector<int> c(256, 0);
    for (char x : program){
        c[x]++;
    }

    long long sol = 0;

    for (int i = 0; i < 256; i++) if (c[i] >= 1) {
        //cout << x << "\n";
        sol += 6*(c[i]-1);
        uniq += (char)i;
    }
    cout << "SOL1 " << sol << "\n";

    long long sol2 = 0;
    do {
        sol2 = max(sol2, fn(uniq));
    } while (next_permutation(uniq.begin(), uniq.end()));

    cout << sol + sol2 << "\n";

    return 0;
}