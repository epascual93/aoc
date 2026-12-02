#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;

int main(){
    freopen("in01a.txt", "r", stdin);

    map<int,int> m;
    int x;
    while (cin >> x){
        m[x]++;
    }

    vector<ii> sol;
    for (auto x : m){
        sol.push_back(ii(-x.second, x.first));
    }
    sort(sol.begin(), sol.end());
    
    long long mul=1;
    for (int i=0; i < 3; i++){
        cout << sol[i].first << " " << sol[i].second << "\n";
        mul *= sol[i].second;
    }

    cout << mul << "\n";

    reverse(sol.begin(), sol.end());
    mul=1;
    for (int i=0; i < 3; i++){
        cout << sol[i].first << " " << sol[i].second << "\n";
        mul *= sol[i].second;
    }

    cout << mul << "\n";

    return 0;
}