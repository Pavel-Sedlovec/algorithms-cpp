#include "hashtable_oa.hpp"

int hashtable_oa::base_hashfunc(int key){
    return std::abs(key) % capacity;
}

int hashtable_oa::linear_hashfunc(int key, int i){
    return (base_hashfunc(key) + i) % capacity;
}