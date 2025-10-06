#include<stdio.h>
#include<vector>
#include<time.h>
#include<set>
#include<algorithm>
using namespace std;

struct Edge{
    int u,v,w;

    Edge() {  }
    Edge(int a,int b,int c) {
        u = a;
        v = b;
        w = c;
    }
};

bool cmp(Edge a, Edge b){
    if(a.w != b.w) return a.w<=b.w;
    else if(a.u != b.u) return a.u<=b.u;
    else return a.v<=b.v;
}

void Kruskal(int n, vector<Edge> edge) {

    int u,v,w;
    int vis[n];

    for(int i=0; i<n; i++) vis[i] = 0;
    sort(edge.begin(),edge.end(),cmp);

    int sum = 0;
    vector<int> edgeKeys;

    for(int i=0; i<edge.size(); i++){

        u = edge[i].u;
        v = edge[i].v;
        w = edge[i].w;

        if(vis[u]==0 || vis[v]==0){
            edgeKeys.push_back(i);
            vis[u]=1;
            vis[v]=1;
            sum += w;
        }
    }
    printf("%d\n",sum);
    printf("Kruskal's algorithm:\n");
    for(int i=0; i<edgeKeys.size(); i++) printf("%d %d\n",edge[edgeKeys[i]].u,edge[edgeKeys[i]].v);
}

void Prim(int n, vector<Edge> edge[]) {

    int u,v,w,root;
    int vis[n],par[n];

    srand(time(NULL));
    root = rand() % n;
    for(int i=0; i<n; i++) vis[i] = -1, par[i] = -1;

    pair<int,int> cur;
    set< pair<int,int> > Q;

    Q.insert(make_pair(0,root));

    while(!Q.empty()){

        cur = *Q.begin();
        vis[cur.second] = cur.first;
        Q.erase(Q.begin());

        for(int i=0; i<edge[cur.second].size(); i++){

            u = cur.second;
            v = edge[u][i].v;
            w = edge[u][i].w;

            if(vis[v]==-1 || vis[v]>vis[u]+w){

                if(vis[v]>vis[u]+w) Q.erase( Q.find(make_pair(vis[v],v)) );

                vis[v] = vis[u]+w;
                par[v] = u;
                Q.insert(make_pair(vis[u]+w,v));
            }
        }
    }
    printf("Prim's Algorithm:\n");
    printf("Root node = %d\n",root);
    for(int i=0; i<n; i++){
        if(par[i] != -1) printf("%d %d\n",par[i],i);
    }

}

int main(){

    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    int n,m;
    int u,v,w,ans;
    scanf("%d %d",&n,&m);

    vector<Edge> edgeForPrim[n],edgeForKruskal;

    for(int i=0; i<m; i++){

        scanf("%d %d %d",&u,&v,&w);
        edgeForKruskal.push_back(Edge(u,v,w));
        edgeForPrim[u].push_back(Edge(u,v,w));
        edgeForPrim[v].push_back(Edge(v,u,w));
    }

    Kruskal(n,edgeForKruskal);
    Prim(n,edgeForPrim);

return 0;
}


