#include <iostream>

using namespace std;

class Node{
public:
    string key;
    string value;
    Node* next;
    Node(string key, string value){
        this->key=key;
        this->value=value;
        next=NULL;
    }
};

class HashTable{
private:
    int Size;
    Node** table;

    int hashFunction(string key){
        unsigned long int hashValue=0;
        for (int i = 0; i < key.length(); i++) {
            hashValue = hashValue*31 +key[i];
        }
        return hashValue%Size;
    }
public:
    HashTable(int Size){
        this->Size=Size;
        table = new Node* [Size];
        for(int i=0; i<Size; i++)
            table[i]=NULL;
    }

    void Insert(string key, string value){
        int index=hashFunction(key);
        Node* current =table[index];
        while(current !=NULL){
            if(current->key ==key){
                current->value=value;
                return;
            }
            current=current->next;
        }
        Node* newNode= new Node(key,value);
        newNode->next=table[index];
        table[index]=newNode;
    }

    string Search(string key){
        int index= hashFunction(key);
        Node* current =table[index];
        while(current!=NULL){
            if(current->key==key){
                return current->value;
            }
            current=current->next;
        }
        return "Key Not Found";
    }

    void Remove(string key){
        int index = hashFunction(key);

        Node* current = table[index];
        Node* previous = NULL;

        while(current != NULL){
            if(current->key == key){
                if(previous == NULL){
                    table[index] = current->next;
                }else{
                    previous->next = current->next;
                }

                delete current;
                cout << "Key Deleted Successfully" << endl;
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Key Not Found" << endl;
    }

    void display(){
        Node* current=NULL;
        for(int i=0; i<Size; i++){
            current = table[i];
            cout<<"index "<<i<<" : ";
            while(current!=NULL){
                cout<<current->key<<":"<<current->value<<" ";
                current=current->next;
            }
            cout<<endl;
        }
    }
};

int main()
{
    HashTable dict(10);
    dict.Insert("name","ahmed");
    dict.Insert("age","23");
    cout<<dict.Search("name")<<endl;
    dict.display();
    dict.Insert("age","25");
    dict.display();
    dict.Remove("age");
    dict.display();

    return 0;
}
