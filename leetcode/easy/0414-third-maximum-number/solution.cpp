class Solution {
public:
    int thirdMax(vector<int>& nums) {
        sort(nums.begin(),nums.end());
        vector <int>v;
        v.push_back(nums[0]);
        for(int i=1;i<nums.size();i++){
            if(nums[i]==nums[i-1]){
                continue;
            }else{
                v.push_back(nums[i]);
            }
        }
        if(v.size()>=3){
            return v[v.size()-3];
        }else{
            return v[v.size()-1];
        }
        
    }
};