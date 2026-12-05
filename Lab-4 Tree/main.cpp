#include <iostream>
#include <queue>
/*
Lab 4 Tree
1. Write a function that takes the root of a binary tree and returns its Maximum Depth / Height, measured by the number of nodes along the longest path.
            1.a.  Approach 1 (Recursive - DFS): Using recursion to explore subtrees.
            1.b. Approach 2 (Iterative - BFS): Using a Queue to traverse the tree level by level without recursion.
*/
using namespace std;

class Node{
public:
    int data;
    Node* right;
    Node* left;
    Node(int data){
        this->data=data;
        right=left=NULL;
    }
};

class Tree{
private:
    Node* root;

    Node* getNodeBydata(int data){
        Node* current =root;
        while(current !=NULL){
            if(data ==current->data){
                return current;
            }else if(data > current->data){
                current=current->right;
            }else{
                current=current->left;
            }
        }
        return NULL;
    }

    Node* getParentBydata(int data){
        Node* current=root;
        while(current!=NULL){
            if((current->left!=NULL && data == current->left->data) || (current->right!=NULL &&data == current->right->data)){
                return current;
            }else if(data > current->data){
                current=current->right;
            }else{
                current=current->left;
            }
        }
        return NULL;
    }

    Node* getMaxRight(Node* node){
        if(node == NULL){
            return NULL;
        }else{
            while(node->right!=NULL)
                node=node->right;
        }
        return node;
    }

    void displayLDR(Node* node){
        if(node==NULL){
            return;
        }
        displayLDR(node->left);
        cout<<node->data<<" ";
        displayLDR(node->right);
    }

    int maxDepthRecursive(Node* node) {
        if (node == NULL) {
            return 0;
        }

        int leftDepth = maxDepthRecursive(node->left);
        int rightDepth = maxDepthRecursive(node->right);

        return 1 + max(leftDepth, rightDepth);
    }
public:
    Tree(){
        root=NULL;
    }

    void add(int data){
        Node* newNode=new Node(data);
        if(root==NULL){
            root=newNode;
        }else{
            Node* current=root;
            char added=1;
            while(added){
                if(data > current->data){
                    if(current->right ==NULL){
                        current->right=newNode;
                        added=0;
                    }else{
                        current=current->right;
                    }
                }else{
                    if(current->left ==NULL){
                        current->left=newNode;
                        added=0;
                    }else{
                        current=current->left;
                    }
                }
            }
        }
    }

    void removeNode(int data) {
        Node* current = getNodeBydata(data);

        if (current == NULL) {
            return;
        }

        if (current == root) {
            if (root->left == NULL && root->right == NULL) {
                root = NULL;
            }else if (root->left == NULL) {
                root = root->right;
            }else if (root->right == NULL) {
                root = root->left;
            }else {
                Node* newRoot = getMaxRight(root->left);
                if (newRoot != root->left) {
                    Node* parent = getParentBydata(newRoot->data);
                    parent->right = newRoot->left;
                    newRoot->left = root->left;
                }

                newRoot->right = root->right;
                root = newRoot;
            }
        }else {
            Node* parent = getParentBydata(current->data);
            if(current->left == NULL && current->right == NULL) {
                if(parent->left == current)
                    parent->left = NULL;
                else
                    parent->right = NULL;
            }else if (current->left == NULL || current->right == NULL) {

                Node* child = (current->left != NULL)? current->left : current->right;
                if (parent->left == current)
                    parent->left = child;
                else
                    parent->right = child;
            }else {
                Node* successor = getMaxRight(current->left);
                Node* successorParent = getParentBydata(successor->data);

                if (successor != current->left) {
                    successorParent->right = successor->left;
                    successor->left = current->left;
                }
                successor->right = current->right;

                if (parent->left == current)
                    parent->left = successor;
                else
                    parent->right = successor;
            }
        }

        delete current;
    }

    void display(){
        displayLDR(root);
        cout<<endl;
    }

    bool searchNode(int data){
        if(getNodeBydata(data)==NULL)
            return 0;
        else
            return 1;
    }

    int getParent(int data){
        Node* current =getParentBydata(data);
        if(current==NULL)
            return -1;
        else
            return current->data;
    }


    int getMaxDepthRecursive() {
        return maxDepthRecursive(root);
    }

    int getMaxDepthBFS() {
        if (root == NULL) {
            return 0;
        }

        queue<Node*> q;
        q.push(root);

        int depth = 0;

        while (!q.empty()) {

            int levelSize = q.size();

            for (int i = 0; i < levelSize; i++) {

                Node* current = q.front();
                q.pop();

                if (current->left != NULL) {
                    q.push(current->left);
                }

                if (current->right != NULL) {
                    q.push(current->right);
                }
            }

            depth++;
        }

        return depth;
    }
};

int main()
{
    Tree t;
    t.add(100);
    t.add(110);
    t.add(120);
    t.add(90);
    t.add(80);
    t.searchNode(100)?cout<<"Found"<<endl:cout<<"Not Found"<<endl;
    t.searchNode(10)?cout<<"Found"<<endl:cout<<"Not Found"<<endl;
    int data = t.getParent(100);
    data==-1?cout<<"root or Not Found"<<endl:cout<<data<<endl;
    data = t.getParent(90);
    data==-1?cout<<"root or Not Found"<<endl:cout<<data<<endl;
    data = t.getParent(80);
    data==-1?cout<<"root or Not Found"<<endl:cout<<data<<endl;
    data = t.getParent(120);
    data==-1?cout<<"root or Not Found"<<endl:cout<<data<<endl;
    t.display();
    cout<<t.getMaxDepthRecursive()<<endl;
    cout<<t.getMaxDepthBFS()<<endl;
    return 0;
}
