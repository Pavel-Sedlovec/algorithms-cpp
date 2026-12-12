#include <iostream>
#include <format>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include <limits>
#include <unordered_map>

struct Node{
    Node* next_;
    Node* prev_;
    int val_;
    Node(Node* next, Node* prev, int val) : next_(next), prev_(prev), val_(val){}
};

struct my_list{
    Node* first = nullptr;
    Node* last = nullptr;
    int capacity = 0;

    Node* add_first(int val){
        Node* node = new Node(first, nullptr, val);
        if(first == nullptr){
            first = node;
            last = first;
        }
        else{
            first->prev_ = node;
            first = node;
        }
        capacity++;
        return node;
    }

    void delete_last(){
        if(first == nullptr) return;
        Node* node = last;
        if(first == last){
            first = nullptr;
            last = nullptr;
        }
        else{
            last = last->prev_;
            last->next_ = nullptr;
        }
        delete node;
        capacity--;
    }


    void remove(Node* b){
        if (b->prev_ == nullptr) return;

        Node* a = b->prev_;
        Node* prev_a = a->prev_;
        Node* next_b = b->next_;

        if(prev_a != nullptr) prev_a->next_= b; else first = b;
        if(next_b != nullptr) next_b->prev_= a; else last = a;

        a->prev_= b;
        a->next_=next_b;

        b->prev_=prev_a;
        b->next_=a;
    } 

    void move_to_first(Node* node){

        if(node == first) return;

        node->prev_->next_ = node->next_;
        
        if(node->next_ != nullptr)
        node->next_->prev_= node->prev_;
        else last = node->prev_;

        node->next_= first;
        node->prev_=nullptr;
        first->prev_=node;

        first = node;
    }
    
    void print_list(){
        Node* node = first;
        while(node != nullptr){
            std::cout << node->val_ << " ";
            node = node->next_;
        }
        std::cout << "\n";
    }

    ~my_list(){
        while(first != nullptr){
            Node* node = first->next_;
            delete first;
            first = node;            
        }
    }
};

int main(){

    int capacity_lru; int n;

    std::cin >> capacity_lru >> n;
    std::vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> arr[i];
    }
    
    std::unordered_map<int, Node*> map;    
    my_list list;

    for(int i = 0; i < n; i++){
        if(map.count(arr[i]) > 0){
            list.move_to_first(map[arr[i]]);
        }
        else{
            if(list.capacity >= capacity_lru){
                int key = list.last->val_;
                map.erase(key);
                list.delete_last();                
            }
            map[arr[i]] = list.add_first(arr[i]);            
        }
    }

    list.print_list();

    return 0;
}