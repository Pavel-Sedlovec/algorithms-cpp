#include "hashtable_oa.hpp"
#include <stdexcept>
#include <iostream>

int hashtable_oa::base_hashfunc(int key){
    return std::abs(key) % capacity;
}

int hashtable_oa::linear_hashfunc(int key, int i){
    return (base_hashfunc(key) + i) % capacity;
}


void hashtable_oa::insert(int key, int T) {
    int first_deleted_index = -1;

    for (size_t i = 0; i < capacity; i++) {
        int hash = linear_hashfunc(key, i);

        if (arr[hash].is_occupied() && arr[hash].key == key) {
            arr[hash].val = T;
            return;
        }

        if (arr[hash].state == State::DELETED && first_deleted_index == -1) {
            first_deleted_index = hash;
        }

        if (arr[hash].is_empty()) {
            int target_index = (first_deleted_index != -1) ? first_deleted_index : hash;

            arr[target_index].key = key;
            arr[target_index].val = T;
            arr[target_index].state = State::OCCUPIED;
            count++;
            return;
        }
    }

    if (first_deleted_index != -1) {
        arr[first_deleted_index].key = key;
        arr[first_deleted_index].val = T;
        arr[first_deleted_index].state = State::OCCUPIED;
        count++;
        return;
    }

    throw std::overflow_error("Hash table is full");
}

int hashtable_oa::search(int key){
    for (size_t i = 0; i < capacity; i++)
    {
        int hash = linear_hashfunc(key, i);

        if(arr[hash].is_empty()){
            throw std::out_of_range("Key not found");
        }  

        if(arr[hash].is_occupied() && arr[hash].key == key){
            return arr[hash].val;
        }              
    }
    throw std::out_of_range("Key not found");
}

bool hashtable_oa::del(int key){
    for (size_t i = 0; i < capacity; i++)
    {
        int hash = linear_hashfunc(key, i);

        if(arr[hash].is_empty()){
            return false;
        }  

        if(arr[hash].is_occupied() && arr[hash].key == key){
            arr[hash].key = 0;
            arr[hash].val = 0;
            arr[hash].state = State::DELETED;
            count--;
            return true;
        }              
    }
    return false;
}
