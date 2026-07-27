#include <iostream>
#include <cassert>
#include "hashtable/hashtable_chain/hashtable_chain.hpp"
#include "hashtable/hashtable_oa/hashtable_oa.hpp"


void test_hashtable_chain() {
    hashtable_chain ht(4);

    std::cout << "Initial capacity: " << ht.get_capacity() << ", count: " << ht.get_count() << std::endl;

    ht.insert(10, 100);
    ht.insert(20, 200);
    ht.insert(30, 300);

    std::cout << "Before rehash - capacity: " << ht.get_capacity() << ", count: " << ht.get_count() << std::endl;

    ht.insert(40, 400);

    std::cout << "After rehash  - capacity: " << ht.get_capacity() << ", count: " << ht.get_count() << std::endl;

    std::cout << "Key 10: " << ht.search(10) << std::endl;
    std::cout << "Key 20: " << ht.search(20) << std::endl;
    std::cout << "Key 30: " << ht.search(30) << std::endl;
    std::cout << "Key 40: " << ht.search(40) << std::endl;
}

void test_hashtable_oa() {
    hashtable_oa<int, int> ht(4);

    std::cout << "Initial capacity: " << ht.get_capacity() << ", count: " << ht.get_count() << std::endl;

    ht.insert(10, 100);
    ht.insert(20, 200);

    ht.insert(30, 300);
    ht.insert(40, 400);

    std::cout << "rehash - capacity: " << ht.get_capacity() << ", count: " << ht.get_count() << std::endl;

    std::cout << "Key 10: " << ht.search(10) << std::endl;
    std::cout << "Key 20: " << ht.search(20) << std::endl;
    std::cout << "Key 30: " << ht.search(30) << std::endl;
    std::cout << "Key 40: " << ht.search(40) << std::endl;

    ht.del(20);
    ht.insert(50, 500);
    std::cout << "Key 50: " << ht.search(50) << std::endl;

    hashtable_oa<int, int> ht_copy(ht);
}

int main(){
    test_hashtable_oa();
    return 0;
}
