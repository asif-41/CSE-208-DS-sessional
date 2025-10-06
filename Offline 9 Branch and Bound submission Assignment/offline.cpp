#include<bits/stdc++.h>
using namespace std;
#define inf 10000000

int n, cost = inf;
int w[105][105];
int path[105];


int minEdge(int i){
    int k = inf;
    for(int j=0; j<n; j++) k = min(k,w[i][j]);
    return k;
}

int secondMinEdge(int i){
    int m = inf, mm = inf;
    for(int j=0; j<n; j++){
        if(w[i][j]<=m){
            mm = m;
            m = w[i][j];
        }
        else if(w[i][j]<mm) mm = w[i][j];
    }
    return mm;
}

void TSPrecursion(int level, int curWeight, vector<int> visited, vector<int> curPath, int lowerBound){


    if(level==n){
        if(w[curPath[level-1]][curPath[0]] != inf)
        {
            int c;
            c = curWeight + w[curPath[level-1]][curPath[0]];
            curPath[level] = curPath[0];

            if(c < cost){
                cost = c;
                for(int i=0; i<=n; i++) path[i] = curPath[i];
            }
        }
        return ;
    }

    for(int i=0; i<n; i++){

        if(visited[i]==1 || w[curPath[level-1]][i]==inf) continue;

        int temp = lowerBound;
        curWeight += w[curPath[level-1]][i];

        if(level==1)
            lowerBound -= (minEdge(curPath[0])+minEdge(i))/2;
        else
            lowerBound -= (secondMinEdge(curPath[level-1]) + minEdge(i))/2;

        if(lowerBound + curWeight < cost){

            visited[i] = 1;
            curPath[level] = i;

            TSPrecursion(level+1, curWeight, visited, curPath, lowerBound);
        }
        lowerBound = temp;
        curWeight -= w[curPath[level-1]][i];
        for(int i=0; i<n; i++) visited[i] = 0;
        for(int i=0; i<level; i++) visited[curPath[i]] = 1;
    }
}



void TSP(){

    cost = inf;

    vector<int> visited, curPath;
    int lowerBound;
    for(int i=0; i<n+5; i++) visited.push_back(0), curPath.push_back(-1);

    visited[0] = 1;
    curPath[0] = 0;

    lowerBound = 0;
    for(int i=0; i<n; i++) lowerBound += minEdge(i) + secondMinEdge(i);
    lowerBound = (lowerBound+1)/2;

    TSPrecursion(1, 0, visited, curPath, lowerBound);

    cout << cost << endl;
    cout << "path: ";
    for(int i=0; i<=n; i++){
        cout << path[i] ;
        if(i<n) cout << " -> ";
        else cout << endl;
    }
}







void permute(vector<int> a, int l, int r){
    if(l==r){
        int p = a[0], c, sum = 0;
        for(int i=1; i<a.size(); i++){
            c = a[i];
            sum += w[p][c];
            p = c;
        }

        if(sum < cost){
            cost = sum;
            for(int i=0; i<=n; i++) path[i] = a[i];
        }
    }
    for(int i=l; i<=r; i++){
        swap(a[l],a[i]);
        permute(a,l+1,r);
    }
}


void bruteForce(){

    vector<int> a;
    for(int i=0; i<n; i++) a.push_back(i);
    a.push_back(0);

    cost = inf;
    permute(a,1,n-1);

    cout << cost << endl;
    cout << "path: " ;
    for(int i=0; i<=n; i++) {
        cout << path[i];
        if(i<n) cout << " -> ";
        else cout << endl;
    }
}




int main(){

    freopen("input.txt", "r", stdin);

    cin >> n;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++) cin >> w[i][j];
        w[i][i] = inf;
    }
    clock_t start = clock();


    //bruteForce();
    TSP();


    clock_t end = clock();
    double time = double(end - start) / double(CLOCKS_PER_SEC);
    cout << time << endl;
}
