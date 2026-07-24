#include "hashtable_oa.hpp"
#include <stdexcept>
#include <iostream>

int hashtable_oa::base_hashfunc(int key){
    return std::abs(key) % capacity;
}

int hashtable_oa::linear_hashfunc(int key, int i){
    return (base_hashfunc(key) + i) % capacity;
}


void hashtable_oa::insert(int key, int T){
    for (size_t i = 0; i < capacity; i++)
    {
        int hash = linear_hashfunc(key, i);

        if(arr[hash].is_occupied() && arr[hash].key == key){
            arr[hash].val = T;
            return;
        }

        if(arr[hash].is_empty()){
            arr[hash].key = key;
            arr[hash].val = T;
            arr[hash].state = State::OCCUPIED;
            return;
        }        
    }
    throw std::overflow_error("Hash table is full");
    
}

int hashtable_oa::search(int key){

}

bool hashtable_oa::del(int key){

}