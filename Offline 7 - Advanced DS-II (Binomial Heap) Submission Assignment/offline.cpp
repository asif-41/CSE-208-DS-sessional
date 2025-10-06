#include<stdio.h>
#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>

#define inf 10000000
using namespace std;

int POWER(int base,int p)
{
    if(p==0) return 1;

    int k = POWER(base,p/2);
    k = k*k;

    if(p % 2 == 1) k = k*base;
    return k;
}

class Node
{
    int key,level;
    Node *par = NULL;
    vector<Node*> child;
    static bool cmp(Node *a, Node *b)
    {
        return a->getChildCount() < b->getChildCount();
    }
public:
    Node()
    {
    }
    Node(int k)
    {
        key = k;
    }
    int getLevel()
    {
        return level;
    }
    int getKey()
    {
        return key;
    }
    Node *getPar()
    {
        return par;
    }
    int getChildCount()
    {
        return child.size();
    }
    Node *getChildren(int i)
    {
        Node *ret = NULL;
        if(i<child.size()) ret = child[i];
        return ret;
    }
    void setPar(Node *parent)
    {
        par = parent;
    }
    void setLevel(int k)
    {
        level = k;
    }
    void setKey(int k)
    {
        key = k;
    }
    void addChild(Node *k)
    {
        child.push_back(k);
        k->setPar(this);
        sort(child.begin(), child.end(), cmp);
    }
    void removeChild(Node *k)
    {
        for(int i=0; i<child.size(); i++)
        {
            if(child[i] != k) continue;

            swap(child[i],child[child.size()-1]);
            child.erase(child.begin()+child.size()-1);
            k->setPar(NULL);
            sort(child.begin(), child.end(), cmp);
            break;
        }
    }
};

class BinomialTree
{
    Node *root;
    int order;
    void heapifyDown(Node *k)
    {
        Node *temp = new Node(k->getKey());
        for(int i=0; i<k->getChildCount(); i++)
        {
            if(k->getChildren(i)->getKey() < temp->getKey())
            {
                temp = k->getChildren(i);
            }
        }
        if(k->getKey() > temp->getKey())
        {
            int kk = temp->getKey();
            temp->setKey(k->getKey());
            k->setKey(kk);
            heapifyDown(temp);
        }
    }
public:
    BinomialTree()
    {
        root = new Node();
    }
    BinomialTree(vector<int> keys,int ord)
    {
        int power,st = 1;
        order = ord;
        root = new Node(keys[0]);
        for(int k=0; k<ord; k++)
        {
            power = POWER(2,k);
            BinomialTree *temp = new BinomialTree(vector<int>(keys.begin()+st,keys.begin()+st+power),k);

            temp->getRoot()->setPar(root);
            root->addChild(temp->getRoot());
        }
        heapifyDown(root);
    }
    int getOrder()
    {
        return order;
    }
    Node *getRoot()
    {
        return root;
    }
    void setOrder(int k)
    {
        order = k;
    }
    void setRoot(Node *k)
    {
        root = k;
    }
    void print()
    {
        Node *cur;
        queue<Node*> Q;
        Q.push(root);
        root->setLevel(0);
        vector< vector<Node*> > level;

        while(!Q.empty())
        {

            cur = Q.front();
            Q.pop();

            if(level.size() == cur->getLevel()) level.push_back( vector<Node*>() );
            level[cur->getLevel()].push_back(cur);

            for(int i=0; i<cur->getChildCount(); i++)
            {
                cur->getChildren(i)->setLevel(cur->getLevel()+1);
                Q.push(cur->getChildren(i));
            }
        }
        for(int i=0; i<level.size(); i++)
        {
            cout << "Level " << i << " : ";
            for(int j=0; j<level[i].size(); j++) cout << level[i][j]->getKey() << " ";
            cout << endl;
        }
    }
};

class BinomialHeap
{
    vector<int> rep;
    vector<BinomialTree*> tree;
public:
    BinomialHeap() { }
    BinomialHeap(vector<int> keys)
    {
        int s = keys.size(), k;
        int st = 0, order = 0, power;

        while(s != 0)
        {
            k = s % 2;
            s /= 2;

            rep.push_back(k);
            if(k != 0)
            {
                power = POWER(2,order);
                vector<int> temp(keys.begin() + st, keys.begin() + st + power);
                st += power;
                BinomialTree *t = new BinomialTree(temp,order);
                tree.push_back(t);
            }
            else tree.push_back(NULL);
            order++;
        }
    }
    vector<int> getRep()
    {
        return rep ;
    }
    vector<BinomialTree*> getTree()
    {
        return tree;
    }
    void setRep(vector<int> r)
    {
        rep = r;
    }
    void setTree(vector<BinomialTree*> t)
    {
        tree = t;
    }
    void insert(int k)
    {
        vector<int> temp;
        temp.push_back(k);
        unionHeap(new BinomialHeap(temp));
    }
    BinomialTree *findMin()
    {
        BinomialTree *ret = new BinomialTree();
        ret->setRoot(new Node(inf));

        for(int i=0; i<rep.size(); i++)
        {
            if(rep[i]==0) continue;

            if(tree[i]->getRoot()->getKey() < ret->getRoot()->getKey())
                ret = tree[i];
        }
        return ret;
    }
    Node *extractMin()
    {

        BinomialTree *del = findMin(), *temp;
        Node *root = del->getRoot();

        if(root->getKey() == inf) return NULL;

        vector<int> r;
        vector<BinomialTree*> tt;
        int order = del->getOrder();

        for(int i=0; i<order; i++)
        {

            temp = new BinomialTree();
            temp->setOrder(i);
            root->getChildren(i)->setPar(NULL);
            temp->setRoot(root->getChildren(i));

            r.push_back(1);
            tt.push_back(temp);
        }
        BinomialHeap *t = new BinomialHeap();
        t->setRep(r);
        t->setTree(tt);

        rep[order] = 0;
        tree[order] = NULL;
        unionHeap(t);

        return root;
    }
    void Union(vector<int> keys)
    {
        unionHeap(new BinomialHeap(keys));
    }
    void unionHeap(BinomialHeap *k)
    {

        int c=0,s;
        BinomialTree *carryTree = NULL;
        vector<int> kRep = k->getRep();
        vector<BinomialTree*> kTree = k->getTree();
        int sz = max(rep.size(), kRep.size())+1;

        for(int i=rep.size(); i<sz; i++) rep.push_back(0),tree.push_back(NULL);
        for(int i=kRep.size(); i<sz; i++) kRep.push_back(0),kTree.push_back(NULL);

        for(int i=0; i<sz; i++)
        {

            s = c + rep[i] + kRep[i];
            c = s/2;
            if(c==0 && s==1 && rep[i]==0)
            {
                carryTree==NULL ? tree[i] = kTree[i] : tree[i]=carryTree;
                carryTree = NULL;
                rep[i] = 1;
            }
            else if(c!=0)
            {
                if(s==3)
                {
                    if(carryTree->getRoot()->getKey() > kTree[i]->getRoot()->getKey()) swap(carryTree,kTree[i]);
                    carryTree->getRoot()->addChild(kTree[i]->getRoot());
                    carryTree->setOrder(carryTree->getOrder() + 1);
                }
                else
                {
                    if(carryTree==NULL) swap(carryTree,tree[i]);
                    else if(kTree[i]==NULL) swap(tree[i],kTree[i]);

                    if(carryTree->getRoot()->getKey() > kTree[i]->getRoot()->getKey()) swap(carryTree,kTree[i]);
                    carryTree->getRoot()->addChild(kTree[i]->getRoot());
                    carryTree->setOrder(carryTree->getOrder() + 1);

                    rep[i] = 0;
                }
            }
        }
    }
    void print()
    {
        cout << "Printing Binomial Heap..." << endl;
        for(int i=0; i<rep.size(); i++)
        {
            if(rep[i]==0) continue;
            cout << "Binomial Tree, B" << i << endl;
            tree[i]->print();
        }
    }
};

int main()
{

    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    BinomialHeap b;
    char c;
    int k;
    Node bleh;

    while(cin >> c)
    {
        if(c=='P')
        {
            b.print();
        }
        else if(c=='F')
        {
            k = b.findMin()->getRoot()->getKey();
            if(k==inf) cout << "Heap is empty" << endl;
            else cout << "Find-Min returned " << k << endl;
        }
        else if(c=='E')
        {
            Node *temp = b.extractMin();
            if(temp==NULL) cout << "Heap is empty" << endl;
            else cout << "Extract-Min returned " << temp->getKey() << endl;
        }
        else if(c=='I')
        {
            cin >> k;
            b.insert(k);
        }
        else if(c=='U')
        {
            vector<int> keys;
            while(scanf("%d",&k)) keys.push_back(k);
            b.Union(keys);
        }
        else
        {
            break;
        }
    }
    return 0;
}
