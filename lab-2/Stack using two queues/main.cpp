#include <iostream>

using namespace std;

class NodeQueue{
public:
    int data;
    NodeQueue* next;
    NodeQueue(int _data){
        data= _data;
        next=NULL;
    }

};

class LinkedListQueue
{
private:
    NodeQueue* Front;
    NodeQueue* Rear;
    int Size;

public:

    LinkedListQueue()
    {
        Front = NULL;
        Rear = NULL;
        Size = 0;
    }

    LinkedListQueue(LinkedListQueue& Queue)
    {
        Front = NULL;
        Rear = NULL;
        Size = 0;

        NodeQueue* current = Queue.Front;

        while (current != NULL)
        {
            Enqueue(current->data);
            current = current->next;
        }
    }

    void Enqueue(int data)
    {
        NodeQueue* newNode = new NodeQueue(data);

        if (IsEmpty())
        {
            Front = newNode;
            Rear = newNode;
        }
        else
        {
            Rear->next = newNode;
            Rear = newNode;
        }

        Size++;
    }

    int Dequeue()
    {
        if (IsEmpty())
        {
            throw "Queue is Empty";
        }

        NodeQueue* backup = Front;
        int data = backup->data;

        Front = Front->next;

        if (Front == NULL){
            Rear = NULL;
        }

        delete backup;
        Size--;

        return data;
    }


    bool IsEmpty()
    {
        return Front == NULL;
    }

    int getFront(){
        if(IsEmpty()){
            throw "Queue is Empty";
        }

        return Front->data;
    }

    int getSize()
    {
        return Size;
    }

    void Clear()
    {
        while (Front != NULL)
        {
            NodeQueue* backup = Front;
            Front = Front->next;
            delete backup;
        }

        Rear = NULL;
        Size = 0;
    }

    LinkedListQueue& operator=(LinkedListQueue& Queue)
    {
        LinkedListQueue temp(Queue);

        NodeQueue* backup = Front;

        Front = temp.Front;
        Rear = temp.Rear;
        Size = temp.Size;

        temp.Front = backup;

        return *this;
    }

    ~LinkedListQueue()
    {
        Clear();
    }
};

class StackUsingTwoQueues{
private:
    LinkedListQueue Queue1;
    LinkedListQueue Queue2;

public:

    StackUsingTwoQueues(){

    }

    void Push(int data){
        Queue2.Enqueue(data);

        while(!Queue1.IsEmpty()){
            Queue2.Enqueue(Queue1.Dequeue());
        }

        while(!Queue2.IsEmpty()){
            Queue1.Enqueue(Queue2.Dequeue());
        }
    }

    int Pop(){
        if(IsEmpty()){
            throw "Stack is Empty";
        }

        return Queue1.Dequeue();
    }

    int Top(){
        if(IsEmpty()){
            throw "Stack is Empty";
        }

        return Queue1.getFront();
    }

    bool IsEmpty(){
        return Queue1.IsEmpty();
    }

    int getSize(){
        return Queue1.getSize();
    }

    void Clear(){
        Queue1.Clear();
        Queue2.Clear();
    }
};

int main()
{
    StackUsingTwoQueues s1;

    try{

        s1.Push(10);
        s1.Push(20);
        s1.Push(30);
        s1.Push(40);

        cout << "Size: " << s1.getSize() << endl;

        cout << "Top: " << s1.Top() << endl;

        cout << "Pop: " << s1.Pop() << endl;
        cout << "Pop: " << s1.Pop() << endl;

        s1.Push(50);

        cout << "Top: " << s1.Top() << endl;

        cout << "Pop: " << s1.Pop() << endl;
        cout << "Pop: " << s1.Pop() << endl;
        cout << "Pop: " << s1.Pop() << endl;

        cout << "Size: " << s1.getSize() << endl;

    }catch(const char* msg){
        cout << msg << endl;
    }

    return 0;
}
