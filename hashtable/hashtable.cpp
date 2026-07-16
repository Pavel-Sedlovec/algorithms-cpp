#include "hashtable.hpp"
#include <stdexcept>

void HashTable::insert(int key, int T){
    int hash = std::abs(key) % SIZE;
    if(!check_element(arr[hash], key)){
        Node* temp = arr[hash];
        arr[hash] = new Node(T,key,temp);
    }
}

int HashTable::search(int key){
    int hash = std::abs(key) % SIZE;
    Node* node = arr[hash];

    while(node != nullptr){
        if(node->key == key){
            return node->T;
        }
        node = node->next;
    }
    throw std::out_of_range("Key not found");
}

bool HashTable::del(int key){
    int hash = std::abs(key) % SIZE;
    Node* node = arr[hash];

    if(node == nullptr) return false;

    if(node->key == key){
        arr[hash] = node->next;
        delete node;
        return true;
    }

    while(node->next != nullptr){
        if(node->next->key == key){
            Node* temp = node->next;
            node->next = temp->next;
            delete temp;
            return true;
        }
        node = node->next;
    }
    return false;
}

bool HashTable::check_element(Node* node, int key){
    while(node != nullptr){
        if(node->key == key){
            return true;
        }
        node = node->next;
    }
    return false;
}