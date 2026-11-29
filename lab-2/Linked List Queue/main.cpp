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

        if (Front == NULL)
        {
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

int main()
{
    LinkedListQueue q1;

    try{
        q1.Enqueue(10);
        q1.Enqueue(20);
        q1.Enqueue(30);
        q1.Enqueue(40);
        cout << "Size: " << q1.getSize() << endl;
    }catch(const char* msg){
        cout<<msg<<endl;
    }

    try{
        cout << "Dequeue: " << q1.Dequeue() << endl;
        cout << "Dequeue: " << q1.Dequeue() << endl;

    }catch(const char* msg){
        cout<<msg<<endl;
    }

    LinkedListQueue q2(q1);

    LinkedListQueue q3;
    q3 = q1;


    try{
        cout << "q2 Dequeue: " << q2.Dequeue() << endl;
        cout << "q3 Dequeue: " << q3.Dequeue() << endl;
        cout << "q1 Dequeue: " << q1.Dequeue() << endl;
    }catch(const char* msg){
        cout<<msg<<endl;
    }

    return 0;
}
