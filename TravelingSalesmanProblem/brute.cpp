#include <iostream>
#include <format>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include <limits>

struct Point{
    std::string name;
    int x;
    int y;
};

double dist_func(Point* p1, Point* p2){
    return (std::sqrt(std::pow(p2->x - p1->x,2)+std::pow(p2->y - p1->y,2)));
}


double total_dist(std::vector<int>& order, std::vector<Point>& list){
    std::size_t n = list.size();
    double result = 0;
    int next;
    for(int i = 0; i<n;i++){
        next = (i+1) % n;
        result +=dist_func(&list[order[i]], &list[order[next]]);
    }
    return result;
}


void solution_brut(std::vector<Point>& list, int start = 0){
    std::size_t n = list.size();
    std::vector<int> best_order(n,0);
    std::vector<int> current_order(n,0);
    double best_weight = std::numeric_limits<double>::max();

    current_order.push_back(start);

    for (int i = 0; i < static_cast<int>(n); i++) {
        if (i != start) {
            current_order.push_back(i);
        }
    }

    do{
        double current_weight = total_dist(current_order,list);
        if(current_weight < best_weight){
            best_order = current_order;
            best_weight = current_weight;
        }
    }while(std::next_permutation(current_order.begin()+1, current_order.end()));
}

int main(){
    std::vector<Point> list;
    list.push_back(Point{"S1", 0,0});
    list.push_back(Point{"S2", 1,0});
    list.push_back(Point{"S3", 10,0});
    list.push_back(Point{"S4", 10,5});
    list.push_back(Point{"S5", 6,-7});
}