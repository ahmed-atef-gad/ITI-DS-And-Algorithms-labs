#include <iostream>

using namespace std;

class Customer {
private:
    int id;
    string name;

public:
    Customer() {
        id = 0;
        name = "";
    }

    Customer(int id, string name) {
        this->id = id;
        this->name = name;
    }

    void setName(string _name){
        name= _name;
    }

    void Display() {
        cout << "ID: " << id<< ", Name: " << name << endl;
    }
};


template <typename T>
class MyVector {
private:
    T* arr;
    int currentSize;
    int currentCapacity;

    void Resize() {
        int newCapacity = currentCapacity * 2;

        T* newArr = new T[newCapacity];

        for (int i = 0; i < currentSize; i++) {
            newArr[i] = arr[i];
        }

        delete[] arr;

        arr = newArr;
        currentCapacity = newCapacity;
    }

public:
    MyVector() {
        currentSize = 0;
        currentCapacity = 2;
        arr = new T[currentCapacity];
    }

    void Push_back(T value) {
        if (currentSize == currentCapacity) {
            Resize();
        }

        arr[currentSize] = value;
        currentSize++;
    }

    void Pop_back() {
        if (currentSize > 0) {
            currentSize--;
        }
    }

    void Clear() {
        currentSize = 0;
    }

    T& operator[](int index) {
    return arr[index];
    }

    const T& operator[](int index) const {
        return arr[index];
    }

    int Size(){
        return currentSize;
    }

    int Capacity(){
        return currentCapacity;
    }

    bool Empty(){
        return currentSize == 0;
    }

    ~MyVector() {
        delete[] arr;
    }
};

int main() {

    cout << "===== Integer Vector =====" << endl;

    MyVector<int> numbers;

    numbers.Push_back(10);
    numbers.Push_back(20);

    cout << "Size: " << numbers.Size() << endl;
    cout << "Capacity: " << numbers.Capacity() << endl;

    numbers.Push_back(30);

    cout << "\nAfter adding 30:" << endl;
    cout << "Size: " << numbers.Size() << endl;
    cout << "Capacity: " << numbers.Capacity() << endl;

    numbers[0] = 100;

    cout << "\nElements: ";
    for (int i = 0; i < numbers.Size(); i++) {
        cout << numbers[i] << " ";
    }
    cout << endl;

    numbers.Pop_back();

    cout << "\nAfter Pop_back:" << endl;
    cout << "Size: " << numbers.Size() << endl;

    numbers.Clear();

    cout << "\nAfter Clear:" << endl;
    cout << "Size: " << numbers.Size() << endl;
    cout << "Capacity: " << numbers.Capacity() << endl;
    cout << "Empty: " << numbers.Empty() << endl;

    cout << "\n===== Double Vector =====" << endl;

    MyVector<double> prices;

    prices.Push_back(10.5);
    prices.Push_back(20.75);
    prices.Push_back(30.25);

    for (int i = 0; i < prices.Size(); i++) {
        cout << prices[i] << " ";
    }
    cout << endl;

    cout << "\n===== Customer Vector =====" << endl;

    MyVector<Customer> customers;

    customers.Push_back(Customer(1, "Ahmed"));
    customers.Push_back(Customer(2, "Mohamed"));
    customers.Push_back(Customer(3, "Ali"));

    customers[2].setName("Ali Ahmed");
    for (int i = 0; i < customers.Size(); i++) {
        customers[i].Display();
    }

    return 0;
}
