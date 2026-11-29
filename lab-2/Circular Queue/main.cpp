#include <iostream>

using namespace std;

class CircularQueue
{
private:
    int* q;
    int head;
    int tail;
    int capacity;

public:

    CircularQueue()
    {
        this->capacity = 5;
        this->head = -1;
        this->tail = -1;

        this->q = new int[this->capacity];
    }

    CircularQueue(int capacity)
    {
        this->capacity = capacity;
        this->head = -1;
        this->tail = -1;

        this->q = new int[this->capacity];
    }

    int Front(){
        if (this->IsEmpty())
        {
            throw "Queue is Empty";
        }else{
            return this->q[this->head];
        }
    }
    int Back(){
        if (this->IsEmpty())
        {
            throw "Queue is Empty";
        }else{
            return this->q[this->tail];
        }
    }
    bool IsEmpty()
    {
        return this->head == -1;
    }

    bool IsFull()
    {
        return (this->tail + 1)% this->capacity == this->head;
    }

    int Size(){
        if(IsEmpty())
            return 0;
        return (tail-head+capacity)%capacity +1;
    }

    void Enqueue(int value)
    {
        if (this->IsFull())
        {
            throw "Queue is Full";
        }else if (this->IsEmpty())
        {
            this->head = 0;
        }

        this->tail= (++this->tail)% this->capacity;

        this->q[this->tail] = value;
    }

    int Dequeue()
    {
        if (this->IsEmpty())
        {
            throw "Queue is Empty";
        }else{
            int value = this->q[this->head];

            if (this->head == this->tail)
            {
                this->head = -1;
                this->tail = -1;
            }
            else
            {
                this->head = (++this->head) % this->capacity;
            }

            return value;
        }
    }

    ~CircularQueue()
    {
        delete[] this->q;
    }
};




int main()
{
    CircularQueue Q1(5);

    try{
        Q1.Enqueue(10);
        Q1.Enqueue(20);
        Q1.Enqueue(30);
        Q1.Enqueue(40);
        Q1.Enqueue(50);
        cout << Q1.Front() << endl;
        cout << Q1.Back() << endl;
        cout << Q1.Size() << endl;
    }catch(const char* msg){
        cout<<msg<<endl;
    }


    try{
        cout << Q1.Dequeue() << endl;
        cout << Q1.Dequeue() << endl;
    }catch(const char* msg){
        cout<<msg<<endl;
    }


    Q1.Enqueue(60);
    Q1.Enqueue(70);

    try{
        cout << Q1.Dequeue() << endl;
        cout << Q1.Dequeue() << endl;
    }catch(const char* msg){
        cout<<msg<<endl;
    }

    return 0;
}
