#include<iostream>
#include<stdio.h>
#include<vector>
#include<queue>
#include<set>
#include<cmath>
#include<algorithm>
#define inf 1000000000
#define EPS 1000
using namespace std;

class Edge{
    int u,v,w;
public:
    Edge() {
    }
    Edge(int a,int b,int c){
        u = a;
        v = b;
        w = c;
    }
    void setStart(int a){
        u = a;
    }
    void setEnd(int a){
        v = a;
    }
    void setWeight(int a){
        w = a;
    }
    int getStart(){
        return u;
    }
    int getEnd(){
        return v;
    }
    int getWeight(){
        return w;
    }
};

class Graph{

    int n;
    bool directed,measured;
    vector<Edge> *edge;
    double **distanceMatrix;
    int **parentMatrix;

public:
    Graph() {
        directed = false;
        measured = false;
    }

    Graph(bool direction){
        directed = direction;
        measured = false;
    }

    void setVertices(int a){
        n = a;
        edge = new vector<Edge>[n];
        distanceMatrix = new double*[n];
        parentMatrix = new int*[n];
        for(int i=0; i<n; i++) {
            distanceMatrix[i] = new double[n];
            parentMatrix[i] = new int[n];
        }
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++) {
                distanceMatrix[i][j] = inf;
                parentMatrix[i][j] = -1;
            }
        }
        measured = false;
    }

    bool addEdge(int u,int v,int w){

        if(u<0 || u>=n) return false;
        else if(v<0 || v>=n) return false;

        measured = false;

        Edge temp(u,v,w);
        edge[u].push_back(temp);

        if(directed == false){
            Edge temp2(v,u,w);
            edge[v].push_back(temp2);
        }
        return true;
    }

    void printGraph(){

        cout << "Graph:" << endl;

        for(int i=0; i<n; i++){
            cout << i+1 << " : ";
            for(int j=0; j<edge[i].size(); j++){
                cout << edge[i][j].getEnd()+1 << "(" <<  edge[i][j].getWeight() << ")";
                if(j != edge[i].size()-1) cout << " --> ";
            }
            cout << endl;
        }
    }

    void removeEdge(int u,int v){

        if(u<0 || u>=n) return ;
        else if(v<0 || v>=n) return ;

        for(int i=0; i<edge[u].size(); i++){
            if(edge[u][i].getEnd() == v){
                edge[u].erase(edge[u].begin()+i);
                measured = false;
                break;
            }
        }

        if(directed == false){
            for(int i=0; i<edge[v].size(); i++){
                if(edge[v][i].getEnd() == u){
                    edge[v].erase(edge[v].begin()+i);
                    break;
                }
            }
        }
    }

    bool isEdge(int u,int v){

        if(u<0 || u>=n) return false;
        else if(v<0 || v>=n) return false;

        for(int i=0; i<edge[u].size(); i++){
            if(edge[u][i].getEnd() == v){
                return true;
            }
        }
        return false;
    }

    Edge* searchEdge(int u,int v){

        if(u<0 || u>=n) return NULL;
        else if(v<0 || v>=n) return NULL;

        for(int i=0; i<edge[u].size(); i++){
            if(edge[u][i].getEnd() == v){
                return &edge[u][i];
            }
        }
        return NULL;
    }

    void reweightEdge(int u,int v,int w){

        if(u<0 || u>=n) return ;
        else if(v<0 || v>=n) return ;

        if(isEdge(u,v)==false) return ;

        measured = false;

        Edge *lol = searchEdge(u,v);
        lol->setWeight(w);
    }

    double getWeight(int u,int v){

        if(u<0 || u>=n) return inf;
        else if(v<0 || v>=n) return inf;

        if(isEdge(u,v)==false) return inf;

        Edge *lol = searchEdge(u,v);
        return lol->getWeight();
    }

    bool bellmanFord(int source,int *saveHereDistance = NULL, int *saveHereParent = NULL){

        if(source<0 || source>=n) return false;

        int u,v,w;
        vector<Edge> EDGE;

        if(saveHereDistance == NULL) saveHereDistance = new int[n];
        if(saveHereParent == NULL) saveHereParent = new int[n];

        for(int i=0; i<n; i++) saveHereDistance[i] = inf, saveHereParent[i] = -1;
        for(int i=0; i<n; i++){
            for(int j=0; j<edge[i].size(); j++)
                EDGE.push_back(edge[i][j]);
        }

        saveHereDistance[source] = 0;

        for(int i=1; i<n; i++){
            for(int j=0; j<EDGE.size(); j++){

                u = EDGE[j].getStart();
                v = EDGE[j].getEnd();
                w = EDGE[j].getWeight();

                if(saveHereDistance[u] != inf && ( saveHereDistance[v]==inf || saveHereDistance[v]>saveHereDistance[u]+w )){
                    saveHereDistance[v] = saveHereDistance[u]+w;
                    saveHereParent[v] = u;
                }
            }
        }
        for(int j=0; j<EDGE.size(); j++){

                u = EDGE[j].getStart();
                v = EDGE[j].getEnd();
                w = EDGE[j].getWeight();

            if(saveHereDistance[u] != inf && saveHereDistance[v] > saveHereDistance[u]+w) return false;
        }
        return true;
    }

    void Dijkstra(int source, int *saveHereDistance = NULL, int*saveHereParent = NULL){

        if(source<0 || source>=n) return ;
        if(saveHereDistance == NULL) saveHereDistance = new int[n];
        if(saveHereParent == NULL) saveHereParent = new int[n];

        for(int i=0; i<n; i++) saveHereDistance[i] = inf, saveHereParent[i] = -1;

        int u,v,w;
        set< pair<int,int> > Q;

        saveHereDistance[source] = 0;
        Q.insert(make_pair(0,source));

        while(!Q.empty()){

            u = (*Q.begin()).second;
            Q.erase(Q.begin());

            for(int i=0; i<edge[u].size(); i++){

                v = edge[u][i].getEnd();
                w = abs(edge[u][i].getWeight());

                if(saveHereDistance[v]==inf || saveHereDistance[v]>saveHereDistance[u]+w){

                    if(saveHereParent[v] != -1) Q.erase(make_pair(saveHereDistance[v],v));
                    saveHereDistance[v] = saveHereDistance[u]+w;
                    saveHereParent[v] = u;
                    Q.insert(make_pair(saveHereDistance[v],v));
                }
            }
        }
    }

    void johnsonsAlgo(){

        cleanSPInfo();

        int u,v,w;
        int delta[n+1];

        Graph g(directed);
        g.setVertices(n+1);

        for(int i=0; i<n; i++){
            for(int j=0; j<edge[i].size(); j++) {

                u = edge[i][j].getStart();
                v = edge[i][j].getEnd();
                w = edge[i][j].getWeight();
                g.addEdge(u,v,w);
            }
        }
        for(int i=0; i<n; i++) g.addEdge(n,i,0);

        if(g.bellmanFord(n,delta) == false) {
            cout << "There is a negative-weight cycle." << endl;
            return ;
        }

        for(int i=0; i<n; i++) g.removeEdge(n,i);

        for(int i=0; i<n; i++){
            for(int j=0; j<edge[i].size(); j++) {

                u = edge[i][j].getStart();
                v = edge[i][j].getEnd();
                w = edge[i][j].getWeight();
                g.reweightEdge(u,v,w+delta[u]-delta[v]);
            }
        }
        //edge edit kora shesh

        for(int i=0; i<n; i++){

            int temp[n+1],par[n+1];
            g.Dijkstra(i,temp,par);

            for(int j=0; j<n; j++){
                distanceMatrix[i][j] = temp[j];
                parentMatrix[i][j] = par[j];
            }
        }
        //dijkstra done

        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(distanceMatrix[i][j]==inf) continue;
                distanceMatrix[i][j] = distanceMatrix[i][j] - delta[i] + delta[j];
            }
        }
        measured = true;
    }

    void floydWarshall(){

        cleanSPInfo();

        int dpDistance[n][n][n+5],dpParent[n][n][n+5];

        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                for(int k=0; k<n+5; k++) dpDistance[i][j][k] = inf, dpParent[i][j][k] = -1;

                if(isEdge(i,j) == true) dpDistance[i][j][0] = getWeight(i,j), dpParent[i][j][0] = i;
            }
        }

        for(int i=0; i<n; i++){
            for(int k=0; k<=n; k++){
                dpDistance[i][i][k] = 0;
                distanceMatrix[i][i] = 0;
            }
        }

        for(int k=1; k<=n; k++){
            for(int i=0; i<n; i++){
                for(int j=0; j<n; j++){

                    dpDistance[i][j][k] = dpDistance[i][j][k-1];
                    dpParent[i][j][k] = dpParent[i][j][k-1];

                    int kk = dpDistance[i][k-1][k-1] + dpDistance[k-1][j][k-1];

                    if(kk < dpDistance[i][j][k]){
                        dpDistance[i][j][k] = kk;
                        dpParent[i][j][k] = dpParent[k-1][j][k-1];
                    }
                }
            }
        }

        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){

                if(i==j && dpDistance[i][i][n] < 0) {
                    cleanSPInfo();
                    return ;
                }

                distanceMatrix[i][j] = (int)dpDistance[i][j][n];
                parentMatrix[i][j] = dpParent[i][j][n];
            }
        }
        measured = true;
    }

    double getShortestPathWeight(int u ,int v){

        if(u<0 || u>=n) return inf;
        else if(v<0 || v>=n) return inf;

        if(measured==false) johnsonsAlgo();
        return distanceMatrix[u][v];
    }

    void printShortestPath(int u, int v){

        if(u<0 || u>=n) return ;
        else if(v<0 || v>=n) return ;
        else if(u==v) {
            cout << "Path: " << u+1 << endl;
            return ;
        }

        if(measured==false) johnsonsAlgo();

        vector< pair<int,int> > ans;
        int cur = v;

        while(parentMatrix[u][cur] != -1){
            ans.push_back(make_pair(cur,getWeight(parentMatrix[u][cur],cur)));
            cur = parentMatrix[u][cur];
        }

        if(ans.size() == 0) {
            cout << "No path from " << u+1 << " to " << v+1 << endl;
            return ;
        }

        cout << "Path: " << u+1 << " --> ";
        for(int i=ans.size()-1; i>=0; i--){
            cout << ans[i].first+1 << "(" << ans[i].second << ")" ;
            if(i==0) cout << endl;
            else cout << " --> " ;
        }
    }

    int getParent(int u,int v){

        if(u<0 || u>=n) return inf;
        else if(v<0 || v>=n) return inf;

        if(measured==false) johnsonsAlgo();
        return parentMatrix[u][v];
    }

    void printDistanceMatrix(){
        cout << "Distance Matrix:" << endl;
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++) {
                if(abs(distanceMatrix[i][j]-inf)<EPS) cout << "INF" << " ";
                else cout << distanceMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    void printPredecessorMatrix(){
        cout << "Predecessor Matrix:" << endl;
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++) {
                if(parentMatrix[i][j]==-1) cout << "NIL" << " ";
                else cout << parentMatrix[i][j]+1 << " ";
            }
            cout << endl;
        }
    }

    void cleanSPInfo(){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++) {
                distanceMatrix[i][j] = inf;
                parentMatrix[i][j] = -1;
            }
        }
        measured = false;
    }

    void getAll(){

        if(measured == false) johnsonsAlgo();

        cout << endl;
        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                cout << "(" << i << "," << j << ") = " << distanceMatrix[i][j] << endl;
                printShortestPath(i,j);
                cout << endl;
            }
        }
    }

    ~Graph(){
        delete[] edge;
        for(int i=0; i<n; i++){
            delete[] distanceMatrix[i];
            delete[] parentMatrix[i];
        }
        delete[] parentMatrix;
        delete[] distanceMatrix;
    }

};

int main(){

    freopen("input.txt","r",stdin);

    int n,m;
    int u,v,w;
    int mamaBari;
    Graph g(true);

    scanf("%d %d",&n,&m);

    g.setVertices(n);
    for(int i=0; i<m; i++){
        scanf("%d %d %d",&u,&v,&w);
        g.addEdge(u-1,v-1,w);
    }
    scanf("%d",&mamaBari);
    mamaBari--;

    g.floydWarshall();

    while(1){

        scanf("%d %d",&u,&v);
        if(u==-1 || v==-1) break;

        u--;
        v--;

        if(g.getShortestPathWeight(u,mamaBari)==inf || g.getShortestPathWeight(mamaBari,v)==inf){
            printf("No path from %d to %d with intermediate POI %d\n\n",u+1,v+1,mamaBari+1);
            break;
        }

        printf("Shortest Path Weight: %d\n",(int)g.getShortestPathWeight(u,mamaBari) + (int)g.getShortestPathWeight(mamaBari,v));

        int p,q,par;
        vector<int> path;

        q = v;

        while(q!=mamaBari) {
            path.push_back(q);
            q = g.getParent(mamaBari,q);

        }
        q = mamaBari;
        while(q!=u){
            path.push_back(q);
            q = g.getParent(u,q);
        }
        reverse(path.begin(),path.end());

        par = u;
        printf("Path: %d --> ",u+1);

        for(int i=0; i<path.size(); i++){
            printf("%d(%d)",path[i]+1,(int)g.getWeight(par,path[i]));
            par = path[i];

            if(i != path.size()-1) printf(" --> ");
            else printf("\n");
        }
    }
return 0;
}


