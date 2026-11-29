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

    int Top(){
        if(head == NULL){
            throw "Stack is Empty";
        }

        return head->data;
    }

    bool IsEmpty(){
        return head == NULL;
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

class QueueUsingTwoStacks{
private:
    LinkedListStack Stack1;
    LinkedListStack Stack2;

public:

    QueueUsingTwoStacks(){

    }

    void Enqueue(int data){
        Stack1.Push(data);
    }

    int Dequeue(){
        if(IsEmpty()){
            throw "Queue is Empty";
        }

        if(Stack2.IsEmpty()){
            while(!Stack1.IsEmpty()){
                Stack2.Push(Stack1.Pop());
            }
        }

        return Stack2.Pop();
    }

    int Front(){
        if(IsEmpty()){
            throw "Queue is Empty";
        }

        if(Stack2.IsEmpty()){
            while(!Stack1.IsEmpty()){
                Stack2.Push(Stack1.Pop());
            }
        }

        return Stack2.Top();
    }

    bool IsEmpty(){
        return Stack1.IsEmpty() && Stack2.IsEmpty();
    }

    int getSize(){
        return Stack1.getSize() + Stack2.getSize();
    }

    void Clear(){
        Stack1.Clear();
        Stack2.Clear();
    }
};

int main()
{
    QueueUsingTwoStacks q1;

    try{
        q1.Enqueue(10);
        q1.Enqueue(20);
        q1.Enqueue(30);
        q1.Enqueue(40);

        cout << "Size: " << q1.getSize() << endl;

        cout << "Dequeue: " << q1.Dequeue() << endl;
        cout << "Dequeue: " << q1.Dequeue() << endl;

        q1.Enqueue(50);
        q1.Enqueue(60);

        cout << "Front: " << q1.Front() << endl;

        cout << "Dequeue: " << q1.Dequeue() << endl;
        cout << "Dequeue: " << q1.Dequeue() << endl;
        cout << "Dequeue: " << q1.Dequeue() << endl;

        cout << "Size: " << q1.getSize() << endl;

    }catch(const char* msg){
        cout << msg << endl;
    }

    return 0;
}
