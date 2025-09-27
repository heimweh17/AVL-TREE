#ifndef AVLT_H
#define AVLT_H

#include <string>
#include <queue>
#include <vector>
#include <iostream>
using namespace std;
class Node{//the node in the tree
public:
    string name;
    int id;
    int height;
    Node *right;
    Node *left;
    Node(string n, int a) {
        name=n;
        id=a;
        height=1;
        left=nullptr;
        right=nullptr;
    }
};

class avlt {
private:
    Node* root;

    int getHeight(Node* n){//help to get height for everything
        if (n!=nullptr) {
            return n->height;
        }
        else{
            return 0;
        }
    }

    int balancefactor(Node* n){//get the balence factor
        if(n!=nullptr){
            int a=getHeight(n->left);
            int b=getHeight(n->right);
            return a-b;
        }
        else{
            return 0;
        }
    }

    void updateHeight(Node *n){//help for the height
        if (n==nullptr) {
            int flag=1;
        }
        else{
            int a=getHeight(n->left);
            int b=getHeight(n->right);
            if(a>b) {
                n->height=a+1;
            }
            else{
                n->height=1+b;
            }
        }
    }

    Node* rightr(Node *node){//right rotation
        Node* leftChild = node->left;
        node->left = leftChild->right;
        leftChild->right = node;
        updateHeight(node);
        updateHeight(leftChild);
        return leftChild;
    }

    Node* leftr(Node *node){//left rotation
        Node* rightChild = node->right;
        node->right = rightChild->left;
        rightChild->left = node;
        updateHeight(node);
        updateHeight(rightChild);
        return rightChild;
    }

    Node* balance(Node *node){//chekc if it need balance. if it need it, do it
        updateHeight(node);
        int bf =balancefactor(node);
        if(bf>1){
            if (balancefactor(node->left)>=0) {
                Node* leftChild = node->left;
                node->left = leftChild->right;
                leftChild->right = node;
                updateHeight(node);
                updateHeight(leftChild);
                return leftChild;
            }
            if (balancefactor(node->left)<0){
                node->left=leftr(node->left);
                Node* leftChild = node->left;
                node->left = leftChild->right;
                leftChild->right = node;
                updateHeight(node);
                updateHeight(leftChild);
                return leftChild;
            }
        }
        if(bf<-1){
            if (balancefactor(node->right)<=0) {
                Node* rightChild = node->right;
                node->right = rightChild->left;
                rightChild->left = node;
                updateHeight(node);
                updateHeight(rightChild);
                return rightChild;
            }
            if (balancefactor(node->right)>0) {
                node->right=rightr(node->right);
                Node* rightChild = node->right;
                node->right = rightChild->left;
                rightChild->left = node;
                updateHeight(node);
                updateHeight(rightChild);
                return rightChild;
            }
        }
        return node;
    }

    Node* inserth(Node* n,string name, int id){//help to insert
        if (n==nullptr){
            Node* aNode=new Node(name, id);
            return aNode;
        }
        else if (id<n->id){
            n->left=inserth(n->left, name, id);
        }
        else{
            if(id>n->id){
                n->right=inserth(n->right, name, id);
            }
            else{
                return n;
            }
        }
        n=balance(n);
        return n;
    }

    bool checkid(Node* n, int id){//determine if the id already exsit
        bool flag=true;
        if (n == nullptr) {
            flag=false;
            return flag;
        }
        if(n->id==id){
            return flag;
        }
        if(id<n->id){
            return checkid(n->left, id);
        }
        else{
            return checkid(n->right, id);
        }
    }

    Node* removeh(Node* n, int id){//help to remove
        if (n==nullptr) {
            return nullptr;
        }
        if(id>n->id){
            n->right=removeh(n->right, id);

        }
        else if(id<n->id){
            n->left=removeh(n->left, id);
        }
        else {
            if(n->left==nullptr&&n->right==nullptr){
                delete n;
                return nullptr;
            }
            else if(n->left==nullptr) {
                Node* tp=n->right;
                delete n;
                return tp;
            }
            else if (n->right==nullptr) {
                Node* tp=n->left;
                delete n;
                return tp;
            }
            Node* t1=n->right;
            while (t1->left!= nullptr&&t1!=nullptr) {
                t1=t1->left;
            }
            n->id=t1->id;
            n->name=t1->name;
            Node* pn= n;
            Node* cn= n->right;
            int flag=0;
            while(flag==0) {
                if(cn->left != nullptr){
                    pn=cn;
                    cn=cn->left;
                }
                else{
                    break;
                }
            }
            n->name=cn->name;
            n->id=cn->id;
            if(pn!=n) {
                pn->left=cn->right;
            }
            else{
                pn->right=cn->right;
            }
            delete cn;
        }
        updateHeight(n);
        return balance(n);
    }

    void searchh2(Node* n,int id){//help to search with id
        if (n==nullptr) {
            cout <<"unsuccessful" <<endl;
            return;
        }
        else{
            if(id<n->id){
                searchh2(n->left, id);
            }
            else if(id>n->id){
                searchh2(n->right, id);
            }
            else{
                cout<<n->name<<endl;
            }
        }
    }

    void searchh1(Node* node,string name,vector<int>& results){//help to search with name
        if (node == nullptr){
            return;
        }

        searchh1(node->left, name, results);
        if (node->name == name) {
            results.push_back(node->id);
        }
        searchh1(node->right, name, results);
    }

    void pinorder(Node* n, bool& flag){//help to print in order
        if(n==nullptr){
            return;
        }
        pinorder(n->left, flag);
        if(flag==false){
            cout<< ", "<<n->name;
        }
        else{
            cout<<n->name;
            flag=false;
        }
        pinorder(n->right,flag);
    }

    void ppreorder(Node* n, bool& flag){//help to print preorder
        if(n==nullptr){
            return;
        }
        if(flag==false){
            cout<< ", "<<n->name;
        }
        else{
            cout<<n->name;
            flag=false;
        }
        ppreorder(n->left,flag);
        ppreorder(n->right,flag);
    }

    void ppostorder(Node* n, bool& flag){//help to post preorder
        if (n==nullptr) {
            return;
        }
        ppostorder(n->left,flag);
        ppostorder(n->right,flag);
        if(flag==false){
            cout<< ", "<<n->name;
        }
        else{
            cout<<n->name;
            flag=false;
        }
    }

    int level(Node* n){//get the number of level in the tree
        if (n==nullptr) {
            return 0;
        }
        int a=level(n->left);
        int b=level(n->right);
        if(a>b){
            return 1+a;
        }
        else{
            return 1+b;
        }
    }

    Node* removeorder(Node* n,int a,int& count){//help to remove several stuff in avltree
        if(n==nullptr){
            return nullptr;
        }
        n->left=removeorder(n->left,a,count);
        count++;
        if (count-1==a) {
            int id=n->id;
            n=removeh(n,id);
        }
        if(n!=nullptr) {
            n->right=removeorder(n->right, a, count);
        }
        if(n!=nullptr){
            updateHeight(n);
        }
        return n;
    }

public:
    avlt(){//constrcture for avltree
        root = nullptr;
    }

    void insert(string name,string a){
        int flag=0;
        int id;
        if(a.length()!=8) {
            cout << "unsuccessful" <<endl;
            return;
        }
            for(char c:a){
                if(!((c>='0'&&c<='9'))){
                    cout << "unsuccessful" <<endl;
                    return;
                }
            }

        id=stoi(a);
        for(char c:name) {
            if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||c==' ')){
                cout << "unsuccessful" <<endl;
                return;
            }
        }
        if (checkid(root, id)){
            cout << "unsuccessful" <<endl;
            return;
        }
        if(flag==1){
            cout << "unsuccessful" <<endl;
            return;
        }
        root=inserth(root,name,id);
        cout << "successful" <<endl;
    }

    void remove(int id){
        Node* node = root;
        while (node != nullptr && node->id!=id){
            if (id < node->id){
                node = node->left;
            } else {
                node = node->right;
            }
        }
        if (node==nullptr){
            cout<<"unsuccessful" <<endl;
            return;
        }
        root=removeh(root, id);
        cout<< "successful" <<endl;
    }

    void search2(int id){//to search with id
        searchh2(root, id);
    }

    void search1(string name){//to search with name
        vector<int> results;
        searchh1(root,name,results);
        if (results.empty()){
            cout <<"unsuccessful"<< endl;
        } else {
            for (int id:results){
                cout<<id<<endl;
            }
        }
    }

    void printInorder(){
        if(root==nullptr){
            cout<<endl;
            return;
        }
        bool flag=true;
        pinorder(root,flag);
        cout<<endl;
    }

    void printPreorder(){
        if(root==nullptr){
            cout<<endl;
            return;
        }
        bool flag=true;
        ppreorder(root,flag);
        cout<<endl;
    }

    void printPostorder(){
        if(root==nullptr){
            cout<<endl;
            return;
        }
        bool flag=true;
        ppostorder(root,flag);
        cout<<endl;
    }

    void printLevelCount(){
        int a=level(root);
        cout<<a<<endl;
    }

    void removeInorder(int n){
        int count=0;
        int nc=0;
        if (root==nullptr){
            return;
        }
        queue<Node*> q;
        q.push(root);
        while (!q.empty()){
            nc++;
            Node* cu=q.front();
            q.pop();
            if (cu->left != nullptr){
                q.push(cu->left);
            }
            if (cu->right != nullptr){
                q.push(cu->right);
            }
        }


        if (n<0||n>=nc){
            cout<<"unsuccessful"<<endl;
            return;
        }
        root=removeorder(root, n, count);
        cout<<"successful"<<endl;
    }
    //destruction
    ~avlt(){
        if (root == nullptr){
            return;
        }
        vector<Node*> nodes;
        nodes.push_back(root);
        int i=0;
        for(i=0;i<nodes.size();i++){
            Node* current=nodes[i];
            if (current->left != nullptr){
                nodes.push_back(current->left);
            }
            if (current->right!=nullptr){
                nodes.push_back(current->right);
            }
        }
        int j;
        for (Node* n:nodes){
            delete n;
        }
    }
};


#endif
