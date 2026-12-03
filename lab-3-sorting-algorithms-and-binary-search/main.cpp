#include <iostream>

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

void Swap(int& x, int&y);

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

    Node* getMiddle(Node* Start, Node* End){
        Node* oneStep = Start;
        Node* twoSteps = Start;

        while (twoSteps != End && twoSteps->next != End) {
            oneStep = oneStep->next;
            twoSteps = twoSteps->next->next;
        }

        return oneStep;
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
            throw "index out of range";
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
            throw "index out of range";
        }else{
            Node* cur = head;
            for(int i=0; i<_index; i++){
                cur=cur->next;
            }
            return cur->data;
        }
    }

    void BubbleSortLinked() {
        if (head == NULL || head == tail)
            return;

        bool swapped;

        do {
            swapped = false;
            Node* cur = head;

            while (cur->next != NULL) {
                if (cur->data > cur->next->data) {
                    Swap(cur->data, cur->next->data);
                    swapped = true;
                }

                cur = cur->next;
            }

        } while (swapped);
    }

    void SelectionSortLinked() {
        Node* cur = head;

        while (cur != NULL) {
            Node* minNode = cur;
            Node* temp = cur->next;

            while (temp != NULL) {
                if (temp->data < minNode->data) {
                    minNode = temp;
                }

                temp = temp->next;
            }

            if (minNode != cur) {
                Swap(cur->data, minNode->data);
            }

            cur = cur->next;
        }
    }

    bool BinarySearchLinked(int target) {
        Node* Start = head;
        Node* End = NULL;

        while (Start != End) {
            Node* mid = getMiddle(Start, End);

            if (mid->data == target) {
                return true;
            }

            else if (mid->data < target) {
                Start = mid->next;
            }

            else {
                End = mid;
            }
        }

        return false;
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

void Swap(int& x, int&y){
    int temp =x;
    x=y;
    y=temp;
}



void InsertionSortArray(int arr[], int Size) {
    for (int i = 1; i < Size; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}


int main() {
    LinkedList l;

    l.add(10);
    l.add(8);
    l.add(1);
    l.add(90);
    l.add(7);

    cout << "Linked List Before sorting: ";
    l.display();

    l.BubbleSortLinked();

    cout << "After Bubble Sort: ";
    l.display();

    l.add(10);
    l.add(8);
    l.add(1);
    l.add(90);
    l.add(7);

    l.SelectionSortLinked();

    cout << "After Selection Sort: ";
    l.display();

    cout << "Search 10: " << (l.BinarySearchLinked(10) ? "Found" : "Not Found") << endl;

    int arr[]={10,8,1,90,7};
    cout << "Array Before sorting: ";
    for(int i =0; i<5; i++){
        cout<<arr[i]<<"\t";
    }
    cout<<endl;
    InsertionSortArray(arr,5);
    cout << "Array After Insertion sorting: ";
    for(int i =0; i<5; i++){
        cout<<arr[i]<<"\t";
    }
    cout<<endl;

    return 0;
}
