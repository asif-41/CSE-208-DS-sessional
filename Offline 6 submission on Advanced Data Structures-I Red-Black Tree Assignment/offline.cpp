#include<stdio.h>
#include<iostream>
#include<vector>

#define null -1
#define NO_COLOR 0
#define BLACK 1
#define RED 2
#define DOUBLE_BLACK 3
#define RED_BLACK 4
#define DOUBLE_RED 5

using namespace std;

class Node{

    int key, color, childCount;
    Node *par, *left, *right;

public:
    Node(){
        key = null;
        color = BLACK;
        par = NULL;
        left = NULL;
        right = NULL;
        childCount = 0;
    }
    Node(Node *bleh){
        this->key = bleh->key;
        this->color = bleh->color;
        this->childCount = bleh->childCount;
        this->par = bleh->par;
        this->right = bleh->right;
        this->left = bleh->left;
    }
    void setKey(int n){ key = n; }
    void setColor(int color) { this->color = color; }
    void setColor(int color1, int color2){
        if(color1==BLACK && color2==BLACK) color = DOUBLE_BLACK;
        else if(color1==BLACK && color2==RED) color = RED_BLACK;
        else if(color1==RED && color2==BLACK) color = RED_BLACK;
    }
    void setPar(Node *par) { this->par = par; }
    void setLeft(Node *left) { this->left = left; }
    void setRight(Node *right) { this->right = right; }

    int getKey(){ return key; }
    int getColor() { return color; }
    Node* getPar() { return par; }
    Node* getLeft() { return left; }
    Node* getRight() { return right; }

    void printColor(){
        cout << ":" ;
        if(color==RED) cout << "r";
        else if(color==BLACK) cout << "b";
    }
    void setChildCount(){
        childCount = 0;
        childCount += left==NULL ? 0 : (left->getChildCount()+1);
        childCount += right==NULL? 0 : (right->getChildCount()+1);
    }
    int getChildCount() {
        setChildCount();
        return childCount;
    }
    Node* getSibling(){
        Node *ret;
        ret = NULL;

        if(par==NULL) return ret;
        if(par->getLeft()==this) ret = par->getRight();
        else if(par->getRight()==this) ret = par->getLeft();

        return ret;
    }
    Node* getUncle(){
        Node *ret;
        ret = NULL;

        if(par!=NULL) ret = par->getSibling();
        return ret;
    }
};

class BST{
    Node *root;
    bool rb;

    Node *inserting(Node *cur, Node *k){
        if(cur->getKey() == null){
            cur = k;

            cur->setRight(new Node());
            cur->setLeft(new Node());

            cur->getRight()->setPar(cur);
            cur->getLeft()->setPar(cur);
        }
        else if(cur->getKey() >= k->getKey()) {
            cur->setLeft(inserting(cur->getLeft(),k));
            cur->getLeft()->setPar(cur);
        }
        else {
            cur->setRight(inserting(cur->getRight(),k));
            cur->getRight()->setPar(cur);
        }

        return cur;
    }
    void printPreOrder(Node *cur){
        if(cur->getKey() == null) return;

        cout << cur->getKey();
        if(rb == true) cur->printColor();

        if(cur->getRight()->getKey() == null && cur->getLeft()->getKey() == null) return ;

        cout << "(";
        printPreOrder(cur->getLeft());
        cout << ")(";
        printPreOrder(cur->getRight());
        cout << ")";

    }
    void printInOrder(Node *cur){
        if(cur->getKey() == null) return;

        if(cur->getLeft()->getKey() != null || cur->getRight()->getKey() != null){
            cout << "(";
            printInOrder(cur->getLeft());
            cout << ")";
        }

        cout << cur->getKey();
        if(rb == true) cur->printColor();

        if(cur->getLeft()->getKey() != null || cur->getRight()->getKey() != null){
            cout << "(";
            printInOrder(cur->getRight());
            cout << ")";
        }
    }
    void printPostOrder(Node *cur){
        if(cur->getKey() == null) return;

        if(cur->getLeft()->getKey() != null || cur->getRight()->getKey() != null){
            cout << "(";
            printPostOrder(cur->getLeft());
            cout << ")(";
            printPostOrder(cur->getRight());
            cout << ")";
        }
        cout << cur->getKey() ;
        if(rb == true) cur->printColor();
    }
    void getAll(vector<int> *arr, Node *cur){
        if(cur->getKey() == null) return ;

        getAll(arr,cur->getLeft());
        arr->push_back(cur->getKey());
        getAll(arr,cur->getRight());
        delete cur;
    }
    Node *create(vector<int> *arr, int l, int r){

        Node *ret = new Node();
        if(l>r) return ret;

        int m = (l+r+1)/2;

        ret->setKey(arr->at(m));
        ret->setRight(create(arr,m+1,r));
        ret->setLeft(create(arr,l,m-1));

        ret->getRight()->setPar(ret);
        ret->getLeft()->setPar(ret);

        return ret;
    }
public:
    BST(){
        root = new Node();
        rb = false;
        }
    BST(Node *k) {
        rb = false;
        root = new Node(k);
        root->setRight(new Node());
        root->setLeft(new Node());

        root->getLeft()->setPar(root);
        root->getRight()->setPar(root);
    }
    BST(Node *arr,int n){
        rb = false;
        for(int i=0; i<n; i++) insert(&arr[i]);
        balance();
    }
    void setRB(bool bleh) { rb = bleh; }
    bool getRB() { return rb; }
    void insert(Node *k){
        if(root->getKey()==null) {
            root = k;
            root->setRight(new Node());
            root->setLeft(new Node());

            root->getRight()->setPar(root);
            root->getLeft()->setPar(root);
            return ;
        }
        inserting(root,k);
    }
    Node *search(Node *k){
        Node *ret = new Node();
        Node *cur = root;

        while(cur->getKey() != null){
            if(cur->getKey() > k->getKey()) cur = cur->getLeft();
            else if(cur->getKey() < k->getKey()) cur = cur->getRight();
            else {
                ret = cur;
                break;
            }
        }
        return ret;
    }
    void preOrderTraversal(){
        cout << "Printing pre order traversal:" << endl;
        printPreOrder(root);
        cout << endl << endl;
    }
    void inOrderTraversal(){
        cout << "Printing in order traversal:" << endl;
        printInOrder(root);
        cout << endl << endl;
    }
    void postOrderTraversal(){
        cout << "Printing post order traversal:" << endl;
        printPostOrder(root);
        cout << endl << endl;
    }
    void printForRBT(){
        printPreOrder(root);
        cout << endl;
    }
    Node *getLeftMost(Node *cur){
        Node *ret;

        while(cur->getKey() != null){
            ret = cur;
            cur = cur->getLeft();
        }
        return ret;
    }
    Node *getInOrderSuccessor(Node *cur){
        Node *ret = new Node();
        if(cur->getRight()->getKey() != null) ret = getLeftMost(cur->getRight());

        return ret;
    }
    Node *del(int k){
        Node *culprit = NULL;
        Node *target, *location, *inOrderSuccessor;
        Node *par, *left, *right;
        int c,cc;

        target = new Node();
        target->setKey(k);

        location = search(target);
        if(location->getKey() == null) return culprit;

        c = location->getColor();
        par = location->getPar();
        right = location->getRight();
        left = location->getLeft();

        if(left->getKey() == null && right->getKey() == null){

            if(par==NULL){
                delete left;
                delete right;
                delete location;
                root = new Node();
            }
            else{
                if(par->getLeft()==location) {
                    par->setLeft(new Node());
                    par->getLeft()->setPar(par);

                    if(rb) {
                        par->getLeft()->setColor(BLACK,c);
                        culprit = par->getLeft();
                    }
                }
                else{
                    par->setRight(new Node());
                    par->getRight()->setPar(par);

                    if(rb){
                        par->getRight()->setColor(BLACK,c);
                        culprit = par->getRight();
                    }
                }
                delete right;
                delete left;
                delete location;
            }
        }
        else if(right->getKey() == null){
            if(par==NULL){
                left->setPar(NULL);
                if(rb){
                    left->setColor(left->getColor(),c);
                    culprit = left;
                }

                root = left;
                delete right;
                delete location;
            }
            else{
                if(par->getLeft()==location){
                    par->setLeft(left);
                    left->setPar(par);
                }
                else {
                    par->setRight(left);
                    left->setPar(par);
                }
                if(rb){
                    left->setColor(left->getColor(),c);
                    culprit = left;
                }
                delete right;
                delete location;
            }
        }
        else if(left->getKey() == null){
            if(par==NULL){
                right->setPar(NULL);
                if(rb){
                    right->setColor(right->getColor(),c);
                    culprit = right;
                }

                root = right;
                delete left;
                delete location;
            }
            else{
                if(par->getLeft()==location){
                    par->setLeft(right);
                    right->setPar(par);
                }
                else {
                    par->setRight(right);
                    right->setPar(par);
                }
                if(rb){
                    right->setColor(right->getColor(),c);
                    culprit = right;
                }
                delete left;
                delete location;
            }
        }
        else{
            inOrderSuccessor = getInOrderSuccessor(location);
            int kk = inOrderSuccessor->getKey();
            culprit = del(kk);
            location->setKey(kk);
        }
        return culprit;
    }
    void balance(){

        if(root->getKey() == null) return ;
        if(rb==true) return ;

        vector<int> *arr = new vector<int>();
        getAll(arr,root);
        root = create(arr,0,arr->size()-1);
        delete arr;
    }
    Node *getRoot() { return root; }
    void leftRotate(Node *a, Node *b){
        Node *bl = b->getLeft(), *ap = a->getPar();

        bl->setPar(a);
        a->setRight(bl);

        a->setPar(b);
        b->setLeft(a);

        b->setPar(ap);
        if(ap==NULL) root = b;
        else{
            if(ap->getRight() == a) ap->setRight(b);
            else ap->setLeft(b);
        }
    }
    void rightRotate(Node *a, Node *b){
        Node *br = b->getRight(), *ap = a->getPar();

        br->setPar(a);
        a->setLeft(br);

        a->setPar(b);
        b->setRight(a);

        b->setPar(ap);
        if(ap==NULL) root = b;
        else {
            if(ap->getRight() == a) ap->setRight(b);
            else ap->setLeft(b);
        }
    }
};

class RBT{
    BST *tree;

    void insertFixUp(Node *z){

        Node *par = z->getPar(), *uncle;

        if(par == NULL) {
            z->setColor(BLACK);
            return ;
        }
        else if(par->getColor() == BLACK) return ;

        //parent exists
        //parent is red
        uncle = z->getUncle();

        if(par->getPar()->getLeft() == par){
            if(uncle->getKey() != null && uncle->getColor() == RED){

                //Case 1.01
                //Parent left child and Red
                //Uncle is red

                uncle->setColor(BLACK);
                par->setColor(BLACK);
                par->getPar()->setColor(RED);
                insertFixUp(par->getPar());
                return ;
            }
            else{
                if(par->getRight() == z){

                    //Case 1.02
                    //Parent left child and Red
                    //Uncle is black or does not exist
                    //z is right child

                    tree->leftRotate(par,z);

                    z = par;
                    par = z->getPar();
                }

                //Case 1.03
                //Parent left child and Red
                //Uncle is black or does not exist
                //z is left child

                Node *parPar = par->getPar();

                par->setColor(BLACK);
                parPar->setColor(RED);
                tree->rightRotate(parPar,par);

                return ;
            }
        }
        else{
            if(uncle->getKey() != null && uncle->getColor()==RED){

                //Case 2.01
                //Parent is right child and Red
                //Uncle is red

                uncle->setColor(BLACK);
                par->setColor(BLACK);
                par->getPar()->setColor(RED);
                insertFixUp(par->getPar());
                return ;
            }
            else{
                if(par->getLeft() == z){

                    //Case 2.02
                    //Parent is right child and Red
                    //Uncle is black or does not exist
                    //z is left child

                    tree->rightRotate(par,z);
                    z = par;
                    par = z->getPar();
                }

                //Case 2.03
                //Parent is right child and red
                //Uncle is black or does not exist
                //z is right child

                Node *parPar = par->getPar();

                parPar->setColor(RED);
                par->setColor(BLACK);
                tree->leftRotate(parPar,par);
                return ;
            }
        }
    }
    void deleteFixUp(Node *x){

        //x is double black
        //or x is red black
        //p is parent of x
        //w is sibling of p

        Node *p = x->getPar(), *w;

        if(p == NULL || x->getColor()==RED_BLACK){
            x->setColor(BLACK);
            return ;
        }
        w = x->getSibling();

        if(p->getLeft() == x){
            if(w->getColor() == RED){

                //Case 1.01
                //X is left child
                //X is double black
                //W is RED

                p->setColor(RED);
                w->setColor(BLACK);
                tree->leftRotate(p,w);
                w = x->getSibling();
            }
            //Now w is always black
            if(w->getLeft()->getColor() == BLACK && w->getRight()->getColor() == BLACK){

                //Case 1.02
                //X is left child
                //X is double black
                //W is black
                //Both children of W is black

                w->setColor(RED);
                x->setColor(BLACK);

                p->setColor(p->getColor(),BLACK);
                deleteFixUp(p);
                return ;
            }
            if(w->getLeft()->getColor() == RED && w->getRight()->getColor() == BLACK){

                //Case 1.03
                //X is left child
                //X is double black
                //W is black
                //Left of W is red
                //Right of W is black

                w->setColor(RED);
                w->getLeft()->setColor(BLACK);
                tree->rightRotate(w,w->getLeft());

                w = x->getSibling();
            }
            if(w->getRight()->getColor() == RED){

                //Case 1.04
                //X is left child
                //X is double black
                //W is black
                //Right of W is red

                x->setColor(BLACK);
                w->setColor(p->getColor());
                w->getRight()->setColor(BLACK);
                p->setColor(BLACK);
                tree->leftRotate(p,w);
            }
        }
        else{
            if(w->getColor() == RED){

                //Case 2.01
                //X is right child
                //X is double black
                //W is RED

                p->setColor(RED);
                w->setColor(BLACK);
                tree->rightRotate(p,w);
                w = x->getSibling();
            }
            //Now w is always black
            if(w->getLeft()->getColor() == BLACK && w->getRight()->getColor() == BLACK){

                //Case 2.02
                //X is right child
                //X is double black
                //W is black
                //Both children of W is black

                w->setColor(RED);
                x->setColor(BLACK);

                p->setColor(p->getColor(),BLACK);
                deleteFixUp(p);
                return ;
            }
            if(w->getLeft()->getColor() == BLACK && w->getRight()->getColor() == RED){

                //Case 2.03
                //X is right child
                //X is double black
                //W is black
                //Right of W is red
                //Left of W is black

                w->setColor(RED);
                w->getRight()->setColor(BLACK);
                tree->leftRotate(w,w->getRight());

                w = x->getSibling();
            }
            if(w->getLeft()->getColor() == RED){

                //Case 2.04
                //X is right child
                //X is double black
                //W is black
                //Left of W is red

                x->setColor(BLACK);
                w->setColor(p->getColor());
                w->getLeft()->setColor(BLACK);
                p->setColor(BLACK);
                tree->rightRotate(p,w);
            }
        }
    }
public:
    RBT() {
        tree = new BST();
        tree->setRB(true);
    }
    void insert(int k){

        Node *bleh = new Node();
        bleh->setKey(k);
        bleh->setColor(RED);

        tree->insert(bleh);
        insertFixUp(bleh);
        print();
    }
    void find(int k){

        Node *bleh = new Node();
        bleh->setKey(k);

        Node *ret = tree->search(bleh);

        if(ret->getKey() == null) cout << "False" << endl;
        else cout << "True" << endl;
    }
    void del(int k){

        Node *culprit = tree->del(k);

        if(culprit != NULL) deleteFixUp(culprit);
        print();
    }
    void print() { tree->printForRBT(); }
};

int main(){

    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);

    RBT rbt;

    char c;
    int k;

    while(cin >> c >> k){

        if(c=='I') rbt.insert(k);
        else if(c=='F') rbt.find(k);
        else if(c=='D') rbt.del(k);
    }
return 0;
}
