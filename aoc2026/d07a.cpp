#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,int> tri;
typedef pair<string,string> pss;
typedef long long ll;

char cad1[100];
char cad2[100];
char cad3[100];

int x[2000], y[2000];
bool det[2000];
map <string, bool> vis;
multimap<int, pair<string,string>> isBet;
multimap<int, pair<string,string>> eqDist;
multimap<int, pair<ii, string> > isFrom;

map<string,int> m;

multimap<pair<string,string>, string> betweenBack;
int totalBet=0;

ii find(string name, bool &found){
    
    int idx = m[name];
    if (det[idx]) {
        found = true;
        return ii(x[idx], y[idx]);
    }

    if (vis[name]){
        found = false;
        return ii(0,0);
    }
    vis[name] = true;
    

    for (auto it = isBet.lower_bound(idx); it != isBet.upper_bound(idx); it++){
    //if (isBet.find(idx) != isBet.end()){
        bool f1, f2;
        ii p1 = find((it->second).first, f1);
        ii p2 = find((it->second).second, f2);
        if (f1 && f2){
            found = true;
            det[idx] = true;
            x[idx] = (p1.first + p2.first)/2;
            y[idx] = (p1.second + p2.second)/2;
            return ii(x[idx], y[idx]);
        }
        //Same nodes but with different name
        //for (auto it2 = betweenBack.lower_bound(it->second); it2 != betweenBack.upper_bound(it->second); it2++){
        //    bool f1;
        //    ii p3 = find(it2->second, f1);
        //    if (f1) {
        //        found = true;
        //        det[idx] = true;
        //        x[idx] = p3.first;
        //        y[idx] = p3.second;
        //        return p3;
        //    }
        //}
    }

    for (auto it = isFrom.lower_bound(idx); it != isFrom.upper_bound(idx); it++){
    //if (isFrom.find(idx) != isFrom.end()){
        bool f1;
        ii p1 = find ((it->second).second, f1);
        if (f1){
            found = true;
            det[idx] = true;
            x[idx] = p1.first + (it->second).first.first;
            y[idx] = p1.second + (it->second).first.second;
            return ii(x[idx], y[idx]);
        }
    }

    for (auto it = eqDist.lower_bound(idx); it != eqDist.upper_bound(idx); it++){
    //if (eqDist.find(idx) != eqDist.end()){
        bool f1, f2;
        ii p1 = find((it->second).first, f1);
        ii p2 = find((it->second).second, f2);
        if (f1 && f2){
            found = true;
            det[idx] = true;
            int D1 = p2.first - p1.first, D2 = p2.second - p1.second;
            x[idx] = p2.first + D1;
            y[idx] = p2.second + D2;
            return ii(x[idx], y[idx]);
        }
    }

    found = false;
    cout << "WTF! " << name << "\n";
    return ii(0,0);
}



int main(){
    freopen("in07.txt", "r", stdin);

    string s;
    
    while (getline(cin, s)) {
        sscanf(s.c_str(), "%s", cad1);
        if (m.find(cad1) == m.end()) m[cad1] = m.size() + 1;
        int idx1 = m[cad1];

        int isAt = s.find("is at");
        if (isAt != -1){
            sscanf(s.c_str() + isAt + 5, "%d,%d", &x[idx1], &y[idx1]);
            det[idx1] = true;
            continue;
        }

        int isBetween = s.find("is between");
        if (isBetween != -1){
            sscanf(s.c_str() + isBetween + 10, "%s and %s", cad2, cad3);
            if (m.find(cad2) == m.end()) m[cad2] = m.size() + 1;
            if (m.find(cad3) == m.end()) m[cad3] = m.size() + 1;
            
            
            string s2 = cad2, s3 = cad3; if (s2 > s3) swap(s2,s3);
            betweenBack.insert(make_pair(pss(s2, s3), cad1));
            totalBet++;
            
            isBet.insert(make_pair(idx1,pss(s2, s3)));

            int idx2 = m[cad2];
            int idx3 = m[cad3];
            eqDist.insert(make_pair(idx2,pss(cad3, cad1)));
            eqDist.insert(make_pair(idx3,pss(cad2, cad1)));
            continue;
        }

        int is = s.find("is");
        if (is != -1){
            int d1,d2;
            sscanf(s.c_str() + is + 2, "%d,%d from %s", &d1, &d2, cad2);
            if (m.find(cad2) == m.end()) m[cad2] = m.size() + 1;
            int idx2 = m[cad2];
            
            isFrom.insert(make_pair(idx1,pair<ii, string>(ii(d1,d2), cad2)));
            isFrom.insert(make_pair(idx2,pair<ii, string>(ii(-d1,-d2), cad1)));
            continue;
        }
    }

    bool f;
    //ii sol = find("SHOVEL", f);
    //cout << sol.first << "," << sol.second << "\n";

    vis.clear();
    ii sol2 = find("X", f);
    cout << "!  " << sol2.first << "," << sol2.second << "\n";

    return 0;
}