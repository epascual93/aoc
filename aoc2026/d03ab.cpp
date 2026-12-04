#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef long long ll;

char cad[200][200];    
int N,M;

int main(){
    freopen("in03.txt", "r", stdin);

    while (cin >> cad[N++]);
    M = strlen(cad[0]);

    ll sol = 0;

    for (int i=0; i < N; i++){
        for (int j=0; j < M; j++) if (cad[i][j] == '#'){        
            // I overwrited part I, but I think just removing k's loop and replacing with k=i will give the solution.
            for (int k = i; k < N; k++){
                for (int l=j+1; l < M; l++) if(cad[k][l] == '#'){
                    int d1 = (k-i), d2 = (l-j);
                    if (d1 == 0 && d2 == 0) continue;

                    if (i + d2 < N && j - d1 >= 0 && cad[i+d2][j-d1] == '#' && 
                        k + d2 < N && l - d1 >= 0 && cad[k+d2][l-d1] == '#'){
                            sol++;
                        //cout << i << " " << j << " " << k << " " << l << "\n";
                    }
                }
            }
        }
    }

    cout << sol << "\n";

    return 0;
}