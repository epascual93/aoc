#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

char cad[100000];    
int N;

int f(char *s){

    for (int L=1; L < N; L++){
        int satisfies=0;
        for (int i=0; i < L; i++){
            set<int> dif;
            for (int j=i; j < N; j+=L) 
                if (s[j] != '?') dif.insert(s[j]);
            if (dif.size() > 1) break;
            satisfies++;
        }
        if (satisfies == L) return L;
    }

    return N;
}

int main(){
    freopen("in04.txt", "r", stdin);

    ll sol = 0;
    while (cin >> cad[N]) {
        N += strlen(cad+N);
    }

    cout << f(cad) << "\n";

    return 0;
}