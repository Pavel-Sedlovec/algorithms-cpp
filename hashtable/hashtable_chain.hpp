#ifndef HASHTABLE_CHAIN_H
#define HASHTABLE_CHAIN_H

#include <cmath>
#include <stdexcept>

class Node {
public:
    Node* next = nullptr;
    int key;
    int T;

    Node(int _T, int _key, Node* _next) 
        : T(_T), key(_key), next(_next) {}

    Node(const Node& other)
        : T(other.T), key(other.key), next(nullptr){}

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
    hashtable_chain(int _capacity = 101) : capacity(_capacity), count(0) {
        arr = new Node*[capacity];
        for (int i = 0; i < capacity; i++) {
            arr[i] = nullptr;
        }
    }

    hashtable_chain(const hashtable_chain& other)
    : capacity(other.capacity), count(0) {
        this->arr = new Node*[capacity]();

        for (int i = 0; i < capacity; i++) {
            Node* curr = other.arr[i];
            while (curr != nullptr) {
                this->insert(curr->key, curr->T);
                curr = curr->next;
            }
        }
    }

    hashtable_chain& operator=(const hashtable_chain& other) {
        if (this != &other) {
            clearing_memory();

            capacity = other.capacity;
            count = 0;
            arr = new Node*[capacity]();

            for (int i = 0; i < capacity; i++) {
                Node* curr = other.arr[i];
                while (curr != nullptr) {
                    this->insert(curr->key, curr->T);
                    curr = curr->next;
                }
            }
        }
        return *this;
    }

    int get_capacity() const { return capacity; }
    int get_count() const { return count; }

    void insert(int, int);
    int search(int);
    bool del(int);

    ~hashtable_chain() {
        clearing_memory();
    }
};

inline void hashtable_chain::insert(int key, int T) {
    if (check_rehash()) {
        rehash(2 * capacity);
    }

    int hash = std::abs(key) % capacity;
    if (!check_element(arr[hash], key)) {
        Node* temp = arr[hash];
        arr[hash] = new Node(T, key, temp);
        count++;
    }
}

inline int hashtable_chain::search(int key) {
    int hash = std::abs(key) % capacity;
    Node* node = arr[hash];

    while (node != nullptr) {
        if (node->key == key) {
            return node->T;
        }
        node = node->next;
    }
    throw std::out_of_range("Key not found");
}

inline bool hashtable_chain::del(int key) {
    int hash = std::abs(key) % capacity;
    Node* node = arr[hash];

    if (node == nullptr) return false;

    if (node->key == key) {
        arr[hash] = node->next;
        delete node;
        count--;
        return true;
    }

    while (node->next != nullptr) {
        if (node->next->key == key) {
            Node* temp = node->next;
            node->next = temp->next;
            delete temp;
            count--;
            return true;
        }
        node = node->next;
    }
    return false;
}

inline bool hashtable_chain::check_element(Node* node, int key) {
    while (node != nullptr) {
        if (node->key == key) {
            return true;
        }
        node = node->next;
    }
    return false;
}

inline bool hashtable_chain::check_rehash() {
    if ((static_cast<double>(count) / capacity) >= 0.75)
        return true;
    return false;
}

inline void hashtable_chain::rehash(int new_capacity) {
    Node** temp_arr = new Node*[new_capacity]();
    for (int i = 0; i < capacity; i++) {
        Node* node = arr[i];
        while (node != nullptr) {
            Node* next_node = node->next;
            int hash = std::abs(node->key) % new_capacity;
            Node* temp_node = temp_arr[hash];
            temp_arr[hash] = node;
            temp_arr[hash]->next = temp_node;

            node = next_node;
        }        
    }
    delete[] arr;
    arr = temp_arr;
    capacity = new_capacity;
}

inline void hashtable_chain::clearing_memory() {
    for (int i = 0; i < capacity; i++) {
        Node* current = arr[i];
        while (current != nullptr) {               
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
    delete[] arr;
}

#endif