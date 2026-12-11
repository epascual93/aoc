#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

int N;
char cad[100][50];



int main(){
    freopen("in11.txt", "r", stdin);

    string s; N=0;
    long long acc = 2026;
    while (getline(cin, s)){
        //cout << "tmp: " << acc << "\n";
        N++;

        char op[10];
        sscanf(s.c_str(), "acc = %*s %s %*s", op);
        int posIf = s.find("if");
        if (posIf != -1){
            ll compVal;
            char comp[10];
            sscanf(s.c_str() + posIf + 3, "%*s %s %I64d", comp, &compVal);

            if (comp[0] == '>' && acc <= compVal) continue;
            if (comp[0] == '<' && acc >= compVal) continue;
        }

        ll val;
        if (op[0] == '+'){
            sscanf(s.c_str(), "acc = %*s %*s %I64d", &val);
            acc += val;
        } else {
            sscanf(s.c_str(), "acc = %I64d", &val);
            acc = val - acc;
        }
    }

    cout << acc << "\n";

    return 0;
}