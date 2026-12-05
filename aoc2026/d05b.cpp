#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

enum ops {
    MUL = 1,
    DIV = 2,
    CONCAT = 3,
    OCT = 4,
    BACKSPACE = 5,
    ARROW=6
};

struct Button {
    int op;
    int value;
    int value2;
};

vector<Button> v;
set<int> sol;

void dfs(int val, int depth){
    if (val > 9999 || sol.find(val) != sol.end()) return;
    sol.insert(val);
    //if (depth == 3) return;

    for (Button b : v){
        if (b.op == CONCAT) dfs(val*10+b.value, depth+1);
        else if (b.op == MUL) dfs(val*b.value, depth+1);
        else if (b.op == DIV) dfs(val/b.value, depth+1);
        else if (b.op == ARROW){
            int newnumber;
            char text[100];
            sprintf(text, "%d", val);
            for (int i=0; text[i]; i++) if (text[i] == b.value + '0') text[i] = b.value2 + '0';
            sscanf(text, "%d", &newnumber);
            dfs(newnumber, depth+1);
        } else if (b.op == OCT) {
            int newnumber;
            char text[100];
            sprintf(text, "%o", val);
            sscanf(text, "%d", &newnumber);
            dfs(newnumber, depth+1);
        } else if (b.op == BACKSPACE) {
             dfs(val/10, depth+1);
        } 
    }
}

int main(){
    freopen("in05.txt", "r", stdin);

    string s;
    
    while (cin >> s) {
        char *c = &s[0];
        c++;

        Button b;

        if (s == "[oct]"){
            b.op = OCT;
        } else if (s == "[bksp]"){
            b.op = BACKSPACE;
        } else if (s.find("->") != -1) {
            b.op = ARROW;
            sscanf(c,"%d->%d", &b.value, &b.value2);
        } else if (*c == '*'){
            b.op = MUL;
            sscanf(c+1, "%d", &b.value);
        } else if (*c == '/'){
            b.op = DIV;
            sscanf(c+1, "%d", &b.value);
        } else {
            b.op = CONCAT;
            sscanf(c, "%d", &b.value);
        }
        v.push_back(b);
    }

    dfs(0, 0);
    ll solSum = 0;
    for (int x : sol) solSum += (ll)x;
    cout << solSum << "\n";


    return 0;
}