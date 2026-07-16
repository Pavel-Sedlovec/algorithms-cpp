#include <iostream>
#include "hashtable/hashtable.hpp"

int main(){
    std::cout << "wfwf" << "\n";
    HashTable ht;
    ht.insert(10, 100);
    ht.insert(15, 200); 
    ht.insert(25, 300);
    std::cout << ht.search(10) << "\n";
    std::cout << ht.search(130) << "\n";
    return 0;
}
