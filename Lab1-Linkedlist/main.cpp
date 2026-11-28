#include <iostream>
#include <stdexcept>

using namespace std;

class Node{
public:
    int data;
    Node* next;
    Node* prev;
    Node(int _data){
        data= _data;
        next = NULL;
        prev=NULL;
    }
};

class LinkedList{
private:
    Node* head;
    Node* tail;
    int index;

    Node* getNodeUsingData(int data){
        Node* cur = head;
        while(cur !=NULL){
            if(cur->data==data){
                return cur;
            }
            cur= cur->next;
        }
        return NULL;
    }

public:
    LinkedList(){
        head=tail= NULL;
        index=-1;
    }

    void add(int data){
        Node* node = new Node(data);
        if(head == NULL){
            head=tail=node;
        }else{
            tail->next= node;
            node->prev=tail;
            tail =node;
        }
        index++;
    }

    void display(){
        if(head==NULL){
            cout<<"LinkedList is empty"<<endl;
            return;
        }
        Node* cur = head;
        while(cur->next != NULL){
            cout<<cur->data<<"\t";
            cur=cur->next;
        }
        cout<<cur->data<<endl;
    }

    bool searchNodeByData(int data){
        Node* node=getNodeUsingData(data);
        if(node == NULL){
            return false;
        }else{
            return true;
        }
    }

    void removeNode(int data){
        Node* node=getNodeUsingData(data);
        if(node==NULL){
            cout<<"Element not found"<<endl;
            return;
        }

        if(node==head){
            if(node==tail){
                head=tail=NULL;
            }else{
                head=head->next;
                head->prev=NULL;
            }
        }else if(tail==node){
            tail=tail->prev;
            tail->next=NULL;
        }else{
            node->prev->next=node->next;
            node->next->prev=node->prev;
        }
        delete node;
        index--;
    }

    void InsertAfter(int data, int afterData){
        Node* node=getNodeUsingData(afterData);
        Node* newNode= new Node(data);
        newNode->next= node->next;
        node->next->prev=newNode;
        newNode->prev=node;
        node->next=newNode;
        index++;
    }

    void InsertBefore(int data, int beforeData){
        Node* node=getNodeUsingData(beforeData);
        Node* newNode= new Node(data);
        newNode->next= node;
        node->prev->next=newNode;
        newNode->prev=node->prev;
        node->prev=newNode;
        index++;
    }

    int GetCount(){
        return index+1;
    }

    int GetDataByIndex(int _index){
        if(_index<0 || _index>index){
            throw out_of_range("index out of range");
        }else{
            Node* cur = head;
            for(int i=0; i<_index; i++){
                cur=cur->next;
            }
            return cur->data;
        }

    }

    int operator[](int _index)
    {
        if(_index<0 || _index>index){
            throw out_of_range("index out of range");
        }else{
            Node* cur = head;
            for(int i=0; i<_index; i++){
                cur=cur->next;
            }
            return cur->data;
        }
    }

    ~LinkedList(){
        Node* cur = head;
        Node* old;
        while(cur!=NULL){
            old=cur;
            cur=cur->next;
            delete old;
        }
        head=tail=NULL;
    }

};

int main()
{
    LinkedList l ;
    l.add(10);
    l.add(50);
    l.add(80);
    l.add(90);
    l.add(70);
    l.display();
    bool ptr=l.searchNodeByData(30);
    if (ptr)
        cout<<"Found"<<endl;
    else
        cout<<"NotFound"<<endl;

    cout<<l.GetDataByIndex(2)<<endl;
    cout<<l[2]<<endl;
    l.InsertAfter(100,90);
    l.InsertBefore(110,70);
    cout<<l.GetCount()<<endl;
    l.display();
    return 0;
}
