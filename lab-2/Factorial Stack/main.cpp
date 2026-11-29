#include <iostream>

using namespace std;

class NodeStack{
public:
    int data;
    NodeStack* next;
    NodeStack(int _data){
        data= _data;
        next=NULL;
    }

};

class LinkedListStack{
private:
    NodeStack* head;
    int Size;
public:
    LinkedListStack(){
        head=NULL;
        Size=0;
    }

    LinkedListStack(LinkedListStack& Stack){
        if(Stack.head==NULL){
            return;
        }
        this->head=NULL;
        NodeStack* current = Stack.head;
        NodeStack* tail= NULL;

        while(current!=NULL){
            NodeStack* newNode= new NodeStack(current->data);
            if(this->head==NULL){
                head=newNode;
                tail=newNode;
            }else{
                tail->next=newNode;
                tail=newNode;
            }
            current=current->next;
        }
        this->Size=Stack.Size;

    }

    void Push(int data){
        NodeStack* newNode= new NodeStack(data);
        newNode->next=head;
        head=newNode;
        Size++;
    }

    int Pop(){
        if(head==NULL){
            throw "Stack is Empty";
        }else{
            NodeStack* backup=head;
            int data= backup->data;
            head=head->next;
            delete backup;
            Size--;
            return data;
        }
    }

    int getSize(){
        return Size;
    }

    void Clear(){
        while(head!=NULL){
            NodeStack* backup=head;
            head= head->next;
            delete backup;
        }
        Size=0;
    }

    LinkedListStack& operator=(LinkedListStack& Stack){
        LinkedListStack temp(Stack);
        NodeStack* backup =head;
        this->head=temp.head;
        this->Size=temp.Size;
        temp.head=backup;
        return *this;
    }
    ~LinkedListStack(){
        Clear();
    }

};

int factorial(int num){
    LinkedListStack l;
    for(int i=num;i>0; i--){
        l.Push(i);
    }
    while(l.getSize()>1){
        l.Push(l.Pop()*l.Pop());
    }
    return l.Pop();
}

int main()
{
    int x=0;
    cout<<"Enter a number to calculate its factorial"<<endl;
    cin>>x;
    cout<<"factorial of "<<x<<" is "<<factorial(x)<<endl;
    return 0;
}
