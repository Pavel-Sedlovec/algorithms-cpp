#ifndef HASHTABLE_OA_HPP
#define HASHTABLE_OA_HPP

#include <stdexcept>
#include <iostream>
#include <cmath>
#include <functional>
#include <utility>

template<
    typename Key,
    typename T,
    typename Hash = std::hash<Key>
>
class hashtable_oa {
public:
    enum class State {
        EMPTY,
        OCCUPIED,
        DELETED
    };

    struct Slot {
        State state = State::EMPTY;
        T val{};
        Key key{};

        bool is_empty() const {
            return state == State::EMPTY;
        }

        bool is_occupied() const {
            return state == State::OCCUPIED;
        }
    };

private:
    size_t capacity;
    Slot* arr;
    size_t count;
    Hash hasher;

    size_t linear_hashfunc(const Key& key, size_t i) const {
        return (hasher(key) + i) % capacity;
    }

    bool check_rehash() const {
        return (static_cast<double>(count) / capacity) >= 0.50;
    }

    void rehash(size_t new_capacity) {
        Slot* new_arr = new Slot[new_capacity]();
        size_t temp_capacity = capacity;
        capacity = new_capacity;

        for (size_t i = 0; i < temp_capacity; i++) {
            if (arr[i].is_occupied()) {
                for (size_t j = 0; j < capacity; j++) {
                    size_t hash = linear_hashfunc(arr[i].key, j);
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
    hashtable_oa(size_t _capacity = 101) : capacity(_capacity), count(0) {
        arr = new Slot[capacity]();
    }

    hashtable_oa(const hashtable_oa& other)
     : capacity(other.capacity), count(other.count), hasher(other.hasher){
        arr = new Slot[capacity]();
        for (size_t i = 0; i < capacity; i++)
        {
            arr[i] = other.arr[i];
        }
        
    }

    hashtable_oa& operator=(const hashtable_oa& other){
        if(&other == this){
            return *this;
        }
        this->clearing_memory();
        this->capacity = other.capacity;
        this->count = other.count;
        this->hasher = other.hasher;
        this->arr = new Slot[capacity]();
        for (size_t i = 0; i < capacity; i++)
        {
            this->arr[i] = other.arr[i];
        }
        return *this;
    }

    hashtable_oa(hashtable_oa&& other) noexcept{
        capacity = other.capacity;
        count = other.count;
        hasher = std::move(other.hasher);
        arr = other.arr;
        other.arr = nullptr;
        other.capacity = 0;
        other.count = 0;
    }

    hashtable_oa& operator=(hashtable_oa&& other) noexcept{
        if(&other == this){
            return *this;
        }
        this->clearing_memory();
        this->capacity = other.capacity;
        this->count = other.count;
        this->hasher = std::move(other.hasher);
        this->arr = other.arr;
        other.arr = nullptr;
        other.capacity = 0;
        other.count = 0;
        return *this;
    }

    ~hashtable_oa() {
        clearing_memory();
    }

    size_t get_capacity() const { return capacity; }
    size_t get_count() const { return count; }

    void insert(const Key& key, const T& val) {
        if (check_rehash()) {
            rehash(2 * capacity);
        }

        int first_deleted_index = -1;

        for (size_t i = 0; i < capacity; i++) {
            size_t hash = linear_hashfunc(key, i);

            if (arr[hash].is_occupied() && arr[hash].key == key) {
                arr[hash].val = val;
                return;
            }

            if (arr[hash].state == State::DELETED && first_deleted_index == -1) {
                first_deleted_index = hash;
            }

            if (arr[hash].is_empty()) {
                size_t target_index = (first_deleted_index != -1) ? first_deleted_index : hash;

                arr[target_index].key = key;
                arr[target_index].val = val;
                arr[target_index].state = State::OCCUPIED;
                count++;
                return;
            }
        }

        if (first_deleted_index != -1) {
            arr[first_deleted_index].key = key;
            arr[first_deleted_index].val = val;
            arr[first_deleted_index].state = State::OCCUPIED;
            count++;
            return;
        }

        throw std::overflow_error("Hash table is full");
    }

    T search(const Key& key) const {
        for (size_t i = 0; i < capacity; i++) {
            size_t hash = linear_hashfunc(key, i);

            if (arr[hash].is_empty()) {
                throw std::out_of_range("Key not found");
            }

            if (arr[hash].is_occupied() && arr[hash].key == key) {
                return arr[hash].val;
            }
        }
        throw std::out_of_range("Key not found");
    }

    bool del(const Key& key) {
        for (size_t i = 0; i < capacity; i++) {
            size_t hash = linear_hashfunc(key, i);

            if (arr[hash].is_empty()) {
                return false;
            }

            if (arr[hash].is_occupied() && arr[hash].key == key) {
                arr[hash].key = Key{};
                arr[hash].val = T{};
                arr[hash].state = State::DELETED;
                count--;
                return true;
            }
        }
        return false;
    }
};

#endif