class Solution {
public:
    vector<int> findMissingElements(vector<int>& nums) {
        int minVal = nums[0];
        int maxVal = nums[0];
        bool present[101] = {false};

        for (int x : nums) {
            if (x < minVal) minVal = x;
            if (x > maxVal) maxVal = x;
            present[x] = true;
        }

        vector<int> ans;
        for (int i = minVal; i <= maxVal; ++i) {
            if (!present[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};