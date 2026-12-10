#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

char cad[1000][1000];
int N = 0;

int mx[] = {0,-1,0,1},
    my[] = {-1,0,1,0};
int dirs[] = {1,2,4,8};
char corner[] = {"F7JL"};

map<char,int> letterDirs;

inline bool valid(int x, int y){
    return x >= 0 && y >= 0 && x < N && y < N && cad[x][y] != '#';
}

inline int inverseDir(int d){
    if (d == 1) return 4;
    if (d == 4) return 1;
    if (d == 2) return 8;
    if (d == 8) return 2;
}

bool compatible(int x, int y, char c, int dir){
    if (!valid(x,y)) return false;
    if (cad[x][y] == '.') return true;
    return (letterDirs[c] & dir) && (letterDirs[cad[x][y]] & inverseDir(dir));
}

bool incompatible(int x, int y, char c, int dir){
    if (!valid(x,y)) return true;
    if (cad[x][y] == '.') return false;
    return !(letterDirs[c] & dir) && !(letterDirs[cad[x][y]] & inverseDir(dir));
}

bool incompatible2(int x, int y, int dir){
    if (!valid(x,y)) return true;
    if (cad[x][y] == '.') return false;
    return !(letterDirs[cad[x][y]] & inverseDir(dir));
}

bool compatible2(int x, int y, char c, int dir){
    return compatible(x,y,c,dir) && cad[x][y] != '.';
}

set<string> comp[4];

int infere(){
    int cont = 0;

    for (int i=0; i < N; i++){
        for (int j=0; j < N; j++) {
            int ni[4], nj[4];
            for (int k=0; k < 4; k++){ ni[k] = i + mx[k], nj[k] = j + my[k]; }
            if (cad[i][j] == '.'){
                for (int k=0; k < 4; k++){
                    if ( incompatible(ni[k]      , nj[k]      , corner[k], dirs[k]) 
                     &&  incompatible(ni[(k+1)%4], nj[(k+1)%4], corner[k], dirs[(k+1)%4]) 
                     &&    compatible(ni[(k+2)%4], nj[(k+2)%4], corner[k], dirs[(k+2)%4]) 
                     &&    compatible(ni[(k+3)%4], nj[(k+3)%4], corner[k], dirs[(k+3)%4])){
                        cont++;
                        cad[i][j] = corner[k];
                        break;
                    }
                    if (compatible2(ni[(k+2)%4], nj[(k+2)%4], corner[k], dirs[(k+2)%4]) 
                     && compatible2(ni[(k+3)%4], nj[(k+3)%4], corner[k], dirs[(k+3)%4])){
                        cont++;
                        cad[i][j] = corner[k];
                        break;
                    }
                }
            }
            if (cad[i][j]=='.'){
                if (compatible2(ni[0],nj[0],'-',1) && compatible2(ni[2],nj[2],'-',4)){
                    cont++;
                    cad[i][j] = '-';
                }
                else if ((compatible2(ni[0],nj[0],'-',1) || compatible2(ni[2],nj[2],'-',4)) && 
                         incompatible2(ni[1],nj[1],2) && incompatible2(ni[3],nj[3],8)){
                    cont++;
                    cad[i][j] = '-';
                }
                if (compatible2(ni[1],nj[1],'|',2) && compatible2(ni[3],nj[3],'|',8)){
                    cont++;
                    cad[i][j] = '|';
                } else if ((compatible2(ni[1],nj[1],'|',2) || compatible2(ni[3],nj[3],'|',8)) &&
                           incompatible2(ni[0],nj[0],1) && incompatible2(ni[2],nj[2],4))
                {
                    cont++;
                    cad[i][j] = '|';
                }
                if (incompatible2(ni[0],nj[0],1) && incompatible2(ni[2],nj[2],4)){
                    cont++;
                    cad[i][j] = '|';
                }
                if (incompatible2(ni[1],nj[1],2) && incompatible2(ni[3],nj[3],8)){
                    cont++;
                    cad[i][j] = '-';
                }
            }
        }
    }

    return cont;
}

int main(){
    freopen("in09.txt", "r", stdin);

    letterDirs['F'] = 4|8;
    letterDirs['L'] = 2|4;
    letterDirs['7'] = 1|8;
    letterDirs['J'] = 1|2;
    letterDirs['-'] = 1|4;
    letterDirs['|'] = 2|8;

    map<char, int> base;
    base['F'] = 5;
    base['L'] = 11;
    base['7'] = 7;
    base['J'] = 13;
    base['-'] = 3;
    base['|'] = 2;

    while (cin >> cad[N]) N++;

    while (infere() > 0);

    long long sol = 0;

    for (int i=0; i < N; i++){
        //cout << cad[i] << "\n";
        long long topFactor = i;
        for (int j=0; cad[i][j]; j++){
            long long rightFactor = 1000*j + 1;
            if (cad[i][j] != '.' && cad[i][j] != '#'){
                sol += base[cad[i][j]] * (topFactor + rightFactor);
            }
        }
    }

    cout << "Solution is " << sol << "\n";

    return 0;
}