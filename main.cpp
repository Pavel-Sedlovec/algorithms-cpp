#include <iostream>
#include "hashtable/hashtable.hpp"

int main(){
    std::cout << "wfwf" << "\n";
    HashTable ht;
    ht.insert(1000, 100);
    ht.insert(10000, 200); 
    ht.insert(100000, 300);
    std::cout << ht.search(1000) << "\n";
    //std::cout << ht.search(130) << "\n";

    std::cout << ht.del(1000) << "\n";
    std::cout << ht.del(10000) << "\n";
    std::cout << ht.del(100000) << "\n";
    return 0;
}
