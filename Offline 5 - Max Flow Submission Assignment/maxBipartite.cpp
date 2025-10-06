#include<stdio.h>
#include<iostream>
#include<vector>
#include<queue>

using namespace std;

#define inf 1000000000

class Edge
{

    int u,v,c,f;

public:

    Edge() {}

    Edge(int u,int v,int c,int f){
        this->u = u;
        this->v = v;
        this->c = c;
        this->f = f;
    }

    void setU(int u){
        this->u = u;
    }

    void setV(int v){
        this->v = v;
    }

    void setC(int c){
        this->c = c;
    }

    void setF(int f){
        this->f = f;
    }

    int getU(){
        return u;
    }

    int getV(){
        return v;
    }

    int getC(){
        return c;
    }

    int getF(){
        return f;
    }
};

class Graph{

    int n;
    vector<Edge> *edge;
    bool directed;

public:
    Graph(bool directed = false) {
        this->directed = directed;
    }

    void setN(int n){
        this->n = n;
        edge = new vector<Edge>[n+1];
    }

    bool getIfDirected() {
        return directed;
    }

    void getEdges(){
        cout << "Number of nodes " << n << endl;
        for(int i=1; i<=n; i++){
            cout << "Edges from node " << i-1 << ": ";
            for(int j=0; j<edge[i].size(); j++) cout << edge[i][j].getV()-1 << "(" << edge[i][j].getC() << ") ";
            cout << endl;
        }
    }

    void printFlow(){
        cout << "Number of nodes " << n << endl;
        for(int i=1; i<=n; i++){
            for(int j=0; j<edge[i].size(); j++) cout << i-1 << "->" << edge[i][j].getV()-1 << " " << edge[i][j].getF() << "/" << edge[i][j].getC() << " " << endl;
        }
    }

    bool isEdge(int u,int v){

        if(u<1 || u>n || v<1 || v>n) return false;

        for(int i=0; i<edge[u].size(); i++){
            if(edge[u][i].getV() == v) return true;
        }
        return false;
    }

    Edge *getEdge(int u,int v){

        if(!isEdge(u,v)) return (new Edge(0,0,0,0));
        for(int i=0; i<edge[u].size(); i++){
            if(edge[u][i].getV() == v) return &edge[u][i];
        }

    }

    void addEdge(Edge a){
        edge[a.getU()].push_back(a);
        if(!directed) edge[a.getV()].push_back(Edge(a.getV(),a.getU(),a.getC(),a.getF()));
    }

    void removeEdge(Edge a){

        int u,v;
        u = a.getU();
        v = a.getV();

        if(!isEdge(u,v)) return ;
        else {

            for(int i=0; i<edge[u].size(); i++){
                if(edge[u][i].getV()==v){
                    swap(edge[u][i],edge[u][edge[u].size()-1]);
                    break;
                }
            }
            edge[u].erase(edge[u].end());
            if(directed==false) removeEdge(Edge(v,u,0,0));
        }
    }

    Graph residual(){

        Graph g(true);

        g.setN(n);

        for(int i=1; i<=n; i++){
            for(int j=0; j<edge[i].size(); j++){

                int u,v,c,f;
                Edge *temp;

                u = edge[i][j].getU();
                v = edge[i][j].getV();
                c = edge[i][j].getC();
                f = edge[i][j].getF();

                if(g.isEdge(u,v)){
                    temp = g.getEdge(u,v);

                    if(temp->getC() + c-f != 0) temp->setC(temp->getC() + c-f);
                    else removeEdge(*temp);
                }
                else{
                    if(c-f != 0) g.addEdge(Edge(u,v,c-f,0));
                }
                if(g.isEdge(v,u)){
                    temp = g.getEdge(v,u);

                    if(temp->getC() + f != 0) temp->setC(temp->getC() + f);
                    else removeEdge(*temp);
                }
                else{
                    if(f!=0) g.addEdge(Edge(v,u,f,0));
                }
            }
        }
        return g;
    }

    void fordFulkerson(int s,int t){

        for(int i=1; i<=n; i++)
            for(int j=0; j<edge[i].size(); j++)
                edge[i][j].setF(0);

        while(1){

            Graph g = residual();
            int path[n+1], increment = inf;
            int F,u,v,c,f;

            for(int i=1; i<=n; i++) path[i] = -1;

            queue<int> Q;
            Q.push(s);
            path[s] = 0;

            while(!Q.empty()){

                F = Q.front();
                Q.pop();

                for(int i=0; i<g.edge[F].size(); i++){

                    u = F;
                    v = g.edge[F][i].getV();
                    if(path[v] != -1) continue;
                    path[v] = u;
                    Q.push(v);
                }
            }
            F = t;
            while(path[F] != -1 && path[F] != 0){
                increment = min(increment,g.getEdge(path[F],F)->getC());
                F = path[F];
            }
            if(F != s) break;

            F = t;
            while(path[F] != -1 && path[F]!=0){

                u = path[F];
                v = F;
                f = getEdge(u,v)->getF();
                getEdge(u,v)->setF(f + increment);
                F = path[F];
            }
            //printFlow();
        }
        //printAnswer(t);
        printAnswerBipartite(s,t);
    }

    void printAnswerBipartite(int s,int t){

        int answer = 0;
        for(int i=1; i<=n; i++){
            if(isEdge(i,t)) answer += getEdge(i,t)->getF();
        }
        cout << answer << endl;

        int u,v,f;

        for(int i=1; i<=n; i++){
            for(int j=0; j<edge[i].size(); j++){

                u = i;
                v = edge[i][j].getV();
                f = edge[i][j].getF();

                if(u==s || v==t || f==0) continue;
                cout << u-1 << " " << v-1 << endl;
            }
        }
        cout << endl;
    }

    void printAnswer(int t){

        int answer = 0;
        for(int i=1; i<=n; i++){
            if(isEdge(i,t)) answer += getEdge(i,t)->getF();
        }
        cout << answer << endl;

        for(int i=1; i<=n; i++){
            for(int j=0; j<edge[i].size(); j++){
                cout << edge[i][j].getU()-1 << " " << edge[i][j].getV()-1 << " " << edge[i][j].getF() << "/" << edge[i][j].getC() << endl;
            }
        }
        cout << endl;
    }

    bool checkBipartite(Graph &g){

        //-1 means not visited
        // 0 means black, Left set
        // 1 means white, Right set

        queue<int> Q;
        int color[n+1],u,v;
        for(int i=1; i<=n; i++) color[i] = -1;

        for(int i=1; i<=n; i++){

            if(color[i] != -1) continue;

            Q.push(i);
            color[i] = 0;

            int f,u,v;
            while(!Q.empty()){

                f = Q.front();
                Q.pop();

                for(int j=0; j<edge[f].size(); j++){

                    u = f;
                    v = edge[f][j].getV();

                    if(color[v]==-1){
                        color[v] = 1-color[u];
                        Q.push(v);
                    }
                    else{
                        if(color[v]==color[u]) return false;
                        else continue;
                    }
                }
            }
        }

        //build graph
        //source n+1
        //sink n+2

        for(int i=1; i<=n; i++){

            if(color[i]==0) g.addEdge(Edge(n+1,i,1,0));
            else if(color[i]==1) g.addEdge(Edge(i,n+2,1,0));

            if(color[i] != 0) continue;

            u = i;
            for(int j=0; j<edge[u].size(); j++){
                v = edge[u][j].getV();
                g.addEdge(Edge(u,v,1,0));
            }
        }
        return true;
    }

    void maxBipartite(){

        Graph g(true);
        g.setN(n+2);

        if(!checkBipartite(g)) {
            cout << "The graph is not bipartite" << endl;
            return ;
        }
        //g.getEdges();
        g.fordFulkerson(n+1,n+2);
    }

};

int main(){

    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int n,m;
    int u,v;
    Graph g;

    cin >> n >> m ;
    g.setN(n);

    for(int i=0; i<m; i++){
        cin >> u >> v;
        g.addEdge(Edge(u+1,v+1,0,0));
    }
    g.maxBipartite();

return 0;
}
