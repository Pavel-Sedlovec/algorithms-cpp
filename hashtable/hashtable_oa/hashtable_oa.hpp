#ifndef HASHTABLE_OA_H
#define HASHTABLE_OA_H

class hashtable_oa{
public:
    enum class State{
        EMPTY,
        OCCUPIED,
        DELETED
    };

    struct Slot
    {
        State state = State::EMPTY;
        int val{0};
        int key{0};

        bool is_empty() const{
            return state == State::EMPTY;
        }

        bool is_occupied() const{
            return state == State::OCCUPIED;
        }
    };
private:
    int capacity;
    Slot* arr;
    int count;

    int base_hashfunc(int key);
    int linear_hashfunc(int key, int i);   
    
    bool check_rehash();
    void rehash(int new_capacity);

    void clearing_memory();

public:
    hashtable_oa(int _capacity = 101): capacity(_capacity), count(0){
        arr = new Slot[capacity]();
    }

    int get_capacity() const { return capacity; }
    int get_count() const { return count; }

    void insert(int, int);
    int search(int);
    bool del(int);

    ~hashtable_oa(){
        clearing_memory();
    }
};

#endif