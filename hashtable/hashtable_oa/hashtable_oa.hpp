#ifndef HASHTABLE_OA_HPP
#define HASHTABLE_OA_HPP

#include <stdexcept>
#include <iostream>
#include <cmath>

class hashtable_oa {
public:
    enum class State {
        EMPTY,
        OCCUPIED,
        DELETED
    };

    struct Slot {
        State state = State::EMPTY;
        int val{0};
        int key{0};

        bool is_empty() const {
            return state == State::EMPTY;
        }

        bool is_occupied() const {
            return state == State::OCCUPIED;
        }
    };

private:
    int capacity;
    Slot* arr;
    int count;

    int base_hashfunc(int key) const {
        return std::abs(key) % capacity;
    }

    int linear_hashfunc(int key, int i) const {
        return (base_hashfunc(key) + i) % capacity;
    }

    bool check_rehash() const {
        return (static_cast<double>(count) / capacity) >= 0.50;
    }

    void rehash(int new_capacity) {
        Slot* new_arr = new Slot[new_capacity]();
        int temp_capacity = capacity;
        capacity = new_capacity;

        for (int i = 0; i < temp_capacity; i++) {
            if (arr[i].is_occupied()) {
                for (int j = 0; j < capacity; j++) {
                    int hash = linear_hashfunc(arr[i].key, j);
                    if (new_arr[hash].is_empty()) {
                        new_arr[hash].key = std::move(arr[i].key);
                        new_arr[hash].val = std::move(arr[i].val);
                        new_arr[hash].state = State::OCCUPIED;
                        break;
                    }
                }
            }
        }
        delete[] arr;
        arr = new_arr;
    }

    void clearing_memory() {
        delete[] arr;
        arr = nullptr;
        capacity = 0;
        count = 0;
    }

public:
    hashtable_oa(int _capacity = 101) : capacity(_capacity), count(0) {
        arr = new Slot[capacity]();
    }

    ~hashtable_oa() {
        clearing_memory();
    }

    int get_capacity() const { return capacity; }
    int get_count() const { return count; }

    void insert(int key, int T) {
        if (check_rehash()) {
            rehash(2 * capacity);
        }

        int first_deleted_index = -1;

        for (int i = 0; i < capacity; i++) {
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

    int search(int key) const {
        for (int i = 0; i < capacity; i++) {
            int hash = linear_hashfunc(key, i);

            if (arr[hash].is_empty()) {
                throw std::out_of_range("Key not found");
            }

            if (arr[hash].is_occupied() && arr[hash].key == key) {
                return arr[hash].val;
            }
        }
        throw std::out_of_range("Key not found");
    }

    bool del(int key) {
        for (int i = 0; i < capacity; i++) {
            int hash = linear_hashfunc(key, i);

            if (arr[hash].is_empty()) {
                return false;
            }

            if (arr[hash].is_occupied() && arr[hash].key == key) {
                arr[hash].key = 0;
                arr[hash].val = 0;
                arr[hash].state = State::DELETED;
                count--;
                return true;
            }
        }
        return false;
    }
};

#endif