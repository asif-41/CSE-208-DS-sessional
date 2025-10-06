#include<stdio.h>
#include<iostream>
#include<stdlib.h>
#include<chrono>
using namespace std;
using namespace std::chrono;

class Queue{

    int *arr,sz;
    int fr,en;

public:

    Queue(){
        arr = new int[2];
        fr = 0;
        en = -1;
        sz = 2;
    }

    void resize(int k){

        int cnt;

        if(fr>en) cnt=0;
        else cnt = en-fr+1;

        int *temp = new int[cnt];
        for(int i=fr,j=0; i<=en; i++,j++) temp[j] = arr[i];

        delete[] arr;

        fr = 0;
        en = cnt-1;
        sz = 2;

        while(sz<cnt+k) sz *= 2;
        arr = new int[sz];

        for(int i=0; i<cnt; i++) arr[i]=temp[i];

        delete[] temp;
    }

    void enqueue(int v){

        if(en+1==sz) resize(1);

        en++;
        arr[en] = v;
    }

    int dequeue(){

        if(empty()==true) {
            cout << "Queue is empty" << endl;
            return NULL;
        }
        int cnt,ret = arr[fr];
        fr++;

        if(fr>en) cnt=0;
        else cnt=en-fr+1;

        if(cnt==0 || cnt*2<=sz) resize(0);

        return ret;
    }

    bool empty(){

        if(fr>en) return true;
        else return false;

    }

    void print(){

        cout << endl << "Printing the queue" << endl;
        cout << "front " << fr << " end " << en << " size " << sz << endl;
        cout << "elements: ";
        for(int i=fr; i<=en; i++) {
            cout << arr[i] << " ";
        }
        cout << endl << endl;
    }

    ~Queue(){
        delete[] arr;
    }
};

class ArrayList{

    int *arr,sz,cnt;

public:

    ArrayList(){

        sz = 2;
        cnt = 0;
        arr = new int[sz];
    }

    int searchItem(int k){

        int ret = -1;

        for(int i=0; i<cnt; i++) {
            if(arr[i] == k) {
                ret = i;
                break;
            }
        }
        return ret;
    }

    void resize(int k){

        int *temp = new int[cnt];
        for(int i=0; i<cnt; i++) temp[i] = arr[i];

        if(k==1) sz *= 2;
        else {
            sz = 2;
            while(sz<cnt) sz *= 2;
        }

        delete[] arr;
        arr = new int[sz];

        for(int i=0; i<cnt; i++) arr[i] = temp[i];
        delete[] temp;
    }

    void insertItem(int k){

        if(cnt==sz) resize(1);

        arr[cnt] = k;
        cnt++;
    }

    void removeItem(int k){

        if(empty()==true) return;

        int j=0;

        for(int i=0; i<cnt; i++){
            if(arr[i] != k) {
                arr[j] = arr[i];
                j++;
            }
        }
        cnt = j;
        if(cnt*2 <= sz) resize(0);
    }

    void removeItemAt(int k){

        if(empty()==true) return;

        for(int i=k+1; i<cnt; i++){
            arr[i-1] = arr[i];
        }
        cnt--;
        if(cnt*2 <= sz) resize(0);
    }

    int getItem(int k){

        if(k<0 || k>=cnt) return NULL;
        else return arr[k];
    }

    int getLength(){
        return cnt;
    }

    bool empty(){
        if(cnt==0) return true;
        else return false;
    }

    void printList(){
        for(int i=0; i<cnt; i++) cout << arr[i] << " ";
    }

    void print(){

        cout << "size " << sz << " count " << cnt << endl;
        cout << "Arraylist: " ;
        for(int i=0; i<cnt; i++) cout << arr[i] << " ";
        cout << endl << endl;

    }

    ~ArrayList(){
        delete[] arr;
    }
};

class Graph{

    int n,e;
    bool directed;
    int *distance,*color,*parent;
    ArrayList *edge;

    void dfsRec(int cur,int par){

        distance[cur] = distance[par]+1;
        parent[cur] = par;

        for(int i=0; i<edge[cur].getLength(); i++){

            int node = edge[cur].getItem(i);

            if(distance[node] != -1 && distance[node]<distance[cur]+1) continue;
            dfsRec(node,cur);
        }
        color[cur] = 1;
        cout << "Node " << cur << " is visited from parent " << par << endl;
    }

public:
    Graph() {
        n = 0;
        e = 0;
        directed = false;
        distance = 0;
        color = 0;
        parent = 0;
        edge = 0;
    }

    Graph(bool direction) {
        directed = direction;
        n = 0;
        e = 0;
        distance = 0;
        color = 0;
        parent = 0;
        edge = 0;
    }

    void setnVertices(int n){
        this->n = n;
        edge = new ArrayList[n];
        distance = new int[n];
        color = new int[n];
        parent = new int[n];
    }

    bool validity(int k){
        if(k>=0 && k<n) return true;
        else return false;
    }

    bool addEdge(int u,int v){

        if(validity(u)==false || validity(v)==false) return false;

        if(isEdge(u,v)==true) return false;

        edge[u].insertItem(v);
        if(directed==false) edge[v].insertItem(u);

        e++;
        return true;
    }

    void printGraph(){

        for(int i=0; i<n; i++){
            cout << "node " << i << " connected to : ";
            edge[i].printList();
            cout << endl;
        }
        cout << endl;
    }

    void removeEdge(int u,int v){

        if(validity(u)==false || validity(v)==false) return;

        edge[u].removeItem(v);
        if(!directed) edge[v].removeItem(u);

        e--;
    }

    bool isEdge(int u,int v){

        if(validity(u)==false || validity(v)==false) return false;

        if(edge[u].searchItem(v) != -1) return true;
        else return false;
    }

    int getOutDegree(int u){

        if(validity(u)==false) return -1;

        return edge[u].getLength();
    }

    int getInDegree(int u){

        if(validity(u)==false) return -1;

        int ret;

        if(!directed) ret = edge[u].getLength();
        else {
            ret = 0;

            for(int i=0; i<n; i++){
                if(edge[i].searchItem(u) != -1) ret++;
            }
        }
        return ret;
    }

    bool hasCommonAdjacent(int u,int v){

        if(validity(u)==false || validity(v)==false) return false;

        for(int i=0; i<n; i++){

            if(edge[u].searchItem(i)!=-1 && edge[v].searchItem(i)!=-1) return true;
        }
        return false;
    }

    void bfs(int u){

        if(validity(u)==false) return;

        for(int i=0; i<n; i++) {
            distance[i] = -1;
            parent[i] = -1;
            color[i] = 0;
        }

        Queue q;
        q.enqueue(u);
        distance[u] = 0;
        parent[u] = u;

        int cur, node;

        cout << "Starting BFS from " << u << endl;

        while(!q.empty()){

            cur = q.dequeue();

            for(int i=0; i<edge[cur].getLength(); i++){

                node = edge[cur].getItem(i);

                if(distance[node] != -1) continue;

                distance[node] = distance[cur] + 1;
                parent[node] = cur;
                q.enqueue(node);
            }
            color[cur] = 1;
            cout << "Node " << cur << " visited" << endl;
        }
    }

    void dfs(int u){

        if(validity(u)==false) return;

        for(int i=0; i<n; i++) {
            distance[i] = -1;
            parent[i] = -1;
            color[i] = 0;
        }

        cout << "Starting DFS from " << u << endl;

        distance[u] = -1;
        parent[u] = u;

        dfsRec(u,u);
    }

    int getDist(int u,int v){

        if(validity(u)==false || validity(v)==false) return -1;

        bfs(u);
        return distance[v];
    }

    void printDistance(int u){

        //bfs(u);
        dfs(u);

        cout << endl;
        for(int i=0; i<n; i++)
            cout << "Distance from " << u << " to " << i << ": " << distance[i] << endl;
        cout << endl;
    }

    ~Graph(){
        delete[] distance;
        delete[] color;
        delete[] parent;
        delete[] edge;
    }
};

void timeCount(bool direction, int n,int e){

    //Creating graph
    Graph g(direction);
    g.setnVertices(n);

    int u,v,cnt=0;

    srand(time(NULL));
    while(cnt<e){

        u = rand() % n;
        v = rand() % n;

        if(u!=v && g.isEdge(u,v) != true) {
            g.addEdge(u,v);
            cnt++;
        }
        else continue;
    }

    //Time_Count
    int node;
    long long timeSum=0;

    for(int i=0; i<10; i++){

        node = rand() % n;

        auto start = high_resolution_clock::now();
        g.bfs(node);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds> (stop-start);

        timeSum += duration.count();
    }
    cout << "Graph with " << n << " vertices and " << e << " edges, ";
    if(direction == true) cout << "directed" << endl;
    else cout << "undirected" << endl;

    cout << "Average time for BFS: " << timeSum/10 << endl;
    cout << endl;


}

void timeRecords(){

    int cnt = 5;
    int ns[] = {1000,2000,4000,8000,16000};

    int n,e;

    for(int i=0; i<cnt; i++){

        int n,e;

        n = ns[i];
        e = n*(n-1)/8;

        for(int j=n; j<=e; j*=2){
            timeCount(true,n,j);
            timeCount(false,n,j);
        }
        cout << endl << endl;
    }
}


//******main function to test your code*************************
int main(void)
{
    //freopen("output.txt","w",stdout);
    //timeRecords();

    int n,choice;
    bool dir;

    printf("Enter your option:\n");
    printf("1. directed graph   2. undirected graph\n");

    scanf("%d",&choice);

    if(choice == 1) dir = true;
    else if(choice == 2) dir = false;

    Graph g(dir);

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    g.setnVertices(n);

    while(1)
    {
        printf("\n");
        printf("1. Add Edge          2. Remove Edge\n");
        printf("3. Is Edge           4. In Degree\n");
        printf("5. Out Degree        6. Distance\n");
        printf("7. Common Adjacent   8. Print Graph\n");
        printf("9. BFS               10. DFS\n");
        printf("11. Exit\n");

        int ch;
        printf("\nChoose an option: ");
        scanf("%d",&ch);

        if(ch==1){
            int u, v;
            scanf("%d %d", &u, &v);
            if(g.addEdge(u, v)==true) printf("Successfully added edge\n");
            else printf("Cannot add edge\n");
        }
        else if(ch==2){
            int u, v;
            scanf("%d %d", &u, &v);
            g.removeEdge(u,v);
            printf("Edge removed if existed\n");
        }
        else if(ch==3)
        {
            int u,v;
            scanf("%d %d",&u,&v);
            if(g.isEdge(u,v)==true) printf("They have an edge\n");
            else printf("They don't have an edge\n");
        }
        else if(ch==4){
            int u;
            scanf("%d",&u);
            printf("In Degree of %d is %d", u, g.getInDegree(u));
            printf("\n");
        }
        else if(ch==8) g.printGraph();
        else if(ch==6){
            int u,v;
            scanf("%d %d",&u,&v);
            int distance = g.getDist(u,v);
            if(distance==-1) printf("No path exists between these two vertices\n");
            else printf("Their distance is %d\n",distance);
        }else if(ch==7){
            int u,v;
            scanf("%d %d",&u,&v);
            if(g.hasCommonAdjacent(u,v)==true) printf("They have common adjacent\n");
            else printf("They don't have common adjacent\n");
        }else if(ch==11){
            break;
        }else if(ch==5){
            int u;
            scanf("%d",&u);
            printf("Out Degree of %d is %d", u, g.getOutDegree(u));
            printf("\n");
        }
        else if(ch==9){
            int u;
            printf("Enter Source: ");
            scanf("%d",&u);
            g.bfs(u);
        }
        else if(ch==10){
            int u;
            printf("Enter Source: ");
            scanf("%d",&u);
            g.dfs(u);
        }
        printf("\n");
    }
}
