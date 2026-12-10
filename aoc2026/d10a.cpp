#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

const int MN = 200;
char cad[MN][MN];    
int dis[MN][MN];
int N,M;

int mx[] = {0,-1,0,1},
    my[] = {-1,0,1,0};

int bfs(int x, int y){
    dis[x][y] = 0;
    queue<ii> q;
    q.push(ii(x,y));

    while (!q.empty()){
        ii f = q.front(); q.pop();
        if (cad[f.first][f.second] == 'S') return dis[f.first][f.second];

        for (int k=0; k < 4; k++){
            int nx = f.first + mx[k], 
                ny = f.second + my[k];
            if (cad[nx][ny] != '#' && dis[f.first][f.second] + 1 < dis[nx][ny]){
                dis[nx][ny] = dis[f.first][f.second] + 1;
                q.push(ii(nx,ny));
            }
        }
    }
}

int main(){
    freopen("in10.txt", "r", stdin);

    string s;
    while (getline(cin, s)){
        sprintf(cad[N], "%s", s.c_str());
        for (int i=0; cad[N][i]; i++) dis[N][i] = 1e9;
        N++;
    }

    vector<int> sols;
    int sol=0;
    for (int i=0; i < N; i++){
        if (strlen(cad[i]) == 0){
            sols.push_back(sol);
            sol=0;
        }
        for (int j=0; cad[i][j]; j++){
            if (cad[i][j] == '@') sol+=bfs(i,j);
        }
    }

    long long bigSol = sol;
    for (int x : sols) bigSol *= (ll)x;

    cout << bigSol << "\n";

    return 0;
}