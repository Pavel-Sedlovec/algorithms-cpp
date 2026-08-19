#include <vector>
#include <unordered_map>

using namespace std; 
class TwoSum {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        std::unordered_map<int, int> map;
        std::vector<int> result;
        for (size_t i = 0; i < nums.size(); i++)
        {
            if(map.count(nums[i]) == 0){
                map[nums[i]] = i;
            }
            if(map.count(target - nums[i]) == 1 && map[target - nums[i]] != i){
                result.emplace_back(map[target - nums[i]]);
                result.emplace_back(i);
                break;
            }
        }
        return result;       
    }
};