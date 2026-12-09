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

void solution_nearest(std::vector<Point>& list, int start){
    std::size_t n = list.size();
    std::vector<bool> vizited(n,false);
    std::vector<std::string> order(n,"");
    int order_indx = 0;
    order[order_indx++] = list[start].name;

    int current = start;
    vizited[current] = true;

    for(int iter = 0; iter < n-1;iter++){
        double min = std::numeric_limits<double>::max();
        int best_indx = -1;
        for(size_t i = 0; i < n; i++){
            if(i != current && vizited[i] == false){
                double dist_ = dist_func(&list[current], &list[i]);
                if(dist_ < min){
                    min = dist_;
                    best_indx = i;
                }
            }
        }
        vizited[best_indx] = true;
        order[order_indx++] = list[best_indx].name;
        current = best_indx;
    }


}

int main()
{
    std::vector<Point> list;
    list.push_back(Point{"S1", 0,0});
    list.push_back(Point{"S2", 1,0});
    list.push_back(Point{"S3", 10,0});
    list.push_back(Point{"S4", 10,5});
    list.push_back(Point{"S5", 6,-7});
}