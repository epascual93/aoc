#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

char cad[100];

set<int> v[4000];

int dis[4][4000];

void bfs(int nod, int D[4000]){
    queue<ii> Q;
    Q.push(ii(nod, 0));
    D[nod] = 0;

    while (!Q.empty()){
        ii elem = Q.front(); Q.pop();
        for (auto x : v[elem.first]) if (D[x] == -1){
            D[x] = elem.second+1;
            Q.push(ii(x, elem.second + 1));
        }
    }
}

ii getCords(int idx){
    ii res;
    int D1 = dis[0][idx], D2 = dis[1][idx];
    res.second = (D1+D2-40)/2;
    res.first = D1 - res.second;
    return res;
}

int main(){
    freopen("in06.txt", "r", stdin);

    memset(dis, -1, sizeof dis);

    string s;
    
    int N=0;
    while (cin >> s) {
        int sep = s.find("-");
        int a;
        sscanf(s.c_str(), "%d", &a);
        N = max(N, a);
        while (sep != -1){
            sep++;
            int b;
            sscanf(s.c_str() + sep, "%d", &b);
            N = max(N, b);
            sep = s.find(',', sep);
            v[a].insert(b);
            v[b].insert(a);
        }
    }

    vector<int> corners;
    cout << "MAX NODE IS " << N << "\n";
    for (int i=1; i <= N; i++){
        if (v[i].size() == 2) 
        {
            bfs(i, dis[corners.size()]);
            corners.push_back(i);
            cout << "corner: " << i << "\n";
        }
    }

    for (int i=1; i <= N; i++){
        if (dis[0][i] != -1 && dis[0][i] == dis[1][i] && dis[0][i] == dis[2][i] && dis[0][i] == dis[3][i]) 
            cout << "EquisDistant is " << i << "\n";
    }

    vector<int> poi = {1,2,3,2026, corners[0], corners[1], corners[2], corners[3]};

    vector<ii> coords = {getCords(1), getCords(2), getCords(3), getCords(2026)};
    for (int i=0; i < 4; i++){
        cout << "Normal Cords are " << coords[i].first << " " << coords[i].second << "\n";
    }

    double A = 0, C = (9.0-5.0*A)/-9.0, K1 = 56 - 9.0*A - 4.0*C;
    double B = 1, D = (24 - 24.0*B)/27.0, K2 = 35.0 - 9.0*B - 4.0*D;

    cout << A << " " << C << " " << K1 << "\n";  
    cout << B << " " << D << " " << K2 << "\n";

    cout << "Sol is: ";                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
    cout << 14*A + 18*C + K1 << ",";
    cout << 14*B + 18*D + K2 << "\n";


    return 0;
}


