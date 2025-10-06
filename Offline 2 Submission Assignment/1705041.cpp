#include<iostream>
#include<stdio.h>
#include<vector>
#include<queue>
#include<set>
#include<cmath>
#define inf 1000000000
using namespace std;

struct edge{
    int u,v,w;

    edge(int a,int b,int c){
        u = a;
        v = b;
        w = c;
    }
};

void printPath(int *par,int *dist,int source,int dest){

    if(dist[dest]==inf){
        cout << "No path exists from node " << source << " to node " << dest << endl << endl;
        return ;
    }

    int u = dest;
    vector<int> ans;

    while(u!=-1){
        ans.push_back(u);
        u = par[u];
    }

    cout << dist[dest] << endl;

    for(int i=ans.size()-1; i>=0; i--){
        cout << ans[i];
        if(i==0) cout << endl;
        else cout << " -> ";
    }
    cout << endl;

}

void bellmanFord(int nodes,int edgeCount,vector<edge> edges,int source,int dest){

    int u,v,w;
    int dist[nodes],par[nodes];

    for(int i=0; i<nodes; i++) dist[i] = inf, par[i] = -1;

    //finding shortest paths

    dist[source] = 0;

    for(int i=1; i<nodes; i++){
        for(int j=0; j<edgeCount; j++){

            u = edges[j].u;
            v = edges[j].v;
            w = edges[j].w;

            if(dist[u]!=inf && (dist[v]==inf || dist[v]>dist[u]+w)) {
                dist[v] = dist[u]+w;
                par[v] = u;
            }
        }
    }
    //checking negative cycle

    for(int i=0; i<edgeCount; i++){

        u = edges[i].u;
        v = edges[i].v;
        w = edges[i].w;

        if(dist[u]!=inf && dist[v]>dist[u]+w) {
            cout << "No shortest path exists as there is a negative cycle" << endl << endl;
            return ;
        }
    }
    //printing solution
    printPath(par,dist,source,dest);
}

void dijkstra(int nodes,int edgeCount,vector<edge> edges,int source,int dest){

    int u,v,w;
    int dist[nodes],par[nodes];

    set<pair<int,int> > Q;
    vector<pair<int,int> > E[nodes];

    for(int i=0; i<nodes; i++) dist[i] = inf, par[i] = -1;
    for(int i=0; i<edgeCount; i++) E[edges[i].u].push_back(make_pair(edges[i].v,edges[i].w));

    //finding shortest paths
    dist[source] = 0;
    Q.insert(make_pair(0,source));

    while(!Q.empty()){

        u = (*Q.begin()).second;
        Q.erase(Q.begin());

        for(int i=0; i<E[u].size(); i++){

            v = E[u][i].first;
            w = abs(E[u][i].second);

            if(dist[v] > dist[u]+w) {

                if(par[v] != -1) Q.erase(make_pair(dist[v],v));

                dist[v] = dist[u]+w;
                par[v] = u;
                Q.insert(make_pair(dist[v],v));
            }
        }
    }
    //printing solution
    printPath(par,dist,source,dest);
}

int main()
{
    freopen("input.txt","r",stdin);

    int n,m;
    cin >> n >> m;

    int u,v,w;
    vector<edge> edges;

    for(int i=0; i<m; i++) {
        cin >> u >> v >> w;
        edges.push_back(edge(u,v,w));
    }
    int s,d;
    cin >> s >> d;

    cout << "Bellman Ford Algorithm:" << endl;
    bellmanFord(n,m,edges,s,d);

    cout << "Dijkstra Algorithm:" << endl;
    dijkstra(n,m,edges,s,d);

return 0;
}
