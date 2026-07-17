#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <cmath>

class Node{
public:
    Node(int _T, int _key, Node* _next) : T(_T), key(_key), next(_next){
    }
    Node* next = nullptr;
    int key;
    int T;
};


class HashTable {
private:
    int capacity;
    Node** arr;
    int count;
    
    void clearing_memory(Node** table);

public:
    HashTable(int _capasity = 101): capacity(_capasity), count(0){
        arr = new Node*[capacity];
        for(int i = 0; i < capacity; i++){
            arr[i] = nullptr;
        }
    }

    int get_capacity() const { return capacity; }
    int get_count() const { return count; }

    bool check_element(Node* node, int key);
    bool check_rehash();
    void rehash(int new_capacity);

    void insert(int, int);
    int search(int);
    bool del(int);

    ~HashTable(){
        for(int i = 0; i < capacity; i++){
            Node* current = arr[i];
            while(current != nullptr){               
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
        delete[] arr;
    }
};

#endif