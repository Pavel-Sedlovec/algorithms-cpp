#include "hashtable.hpp"

void HashTable::insert(int key, int T){
    int hash = std::abs(key) % SIZE;
    if(!check_element(arr[hash], key)){
        Node* temp = arr[hash];
        arr[hash] = new Node(T,key,temp);
    }
}

// int HashTable::search(int key){
//     return arr[key];
// }

// int HashTable::del(int key){
//     int T = arr[key];
//     arr[key] = 0;
//     return T;
// }

bool HashTable::check_element(Node* node, int key){
    while(node != nullptr){
        if(node->key == key){
            return true;
        }
        node = node->next;
    }
    return false;
}