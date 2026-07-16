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
    static const int SIZE = 100;
    Node* arr[SIZE];
public:
    HashTable(){
        for(int i = 0; i < SIZE; i++){
            arr[i] = nullptr;
        }
    }

    bool check_element(Node* node, int key);

    void insert(int, int);
    int search(int);
    bool del(int);

    ~HashTable(){
        for(int i = 0; i < SIZE; i++){
            Node* current = arr[i];
            while(current != nullptr){               
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }
            arr[i] = nullptr;
        }
    }
};

#endif