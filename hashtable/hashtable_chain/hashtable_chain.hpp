#ifndef HASHTABLE_CHAIN_H
#define HASHTABLE_CHAIN_H

#include <cmath>

class Node{
public:
    Node(int _T, int _key, Node* _next) : T(_T), key(_key), next(_next){
    }
    Node* next = nullptr;
    int key;
    int T;
};


class hashtable_chain {
private:
    int capacity;
    Node** arr;
    int count;
    
    void clearing_memory();
    bool check_element(Node* node, int key);
    bool check_rehash();
    void rehash(int new_capacity);

public:
    hashtable_chain(int _capacity = 101): capacity(_capacity), count(0){
        arr = new Node*[capacity];
        for(int i = 0; i < capacity; i++){
            arr[i] = nullptr;
        }
    }

    int get_capacity() const { return capacity; }
    int get_count() const { return count; }

    void insert(int, int);
    int search(int);
    bool del(int);

    ~hashtable_chain(){
        clearing_memory();
    }
};

#endif