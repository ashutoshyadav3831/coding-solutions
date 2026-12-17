class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        int seen[1001] = {0};
        vector<int> result;

        for (int num : nums1) {
            seen[num] = 1;
        }

        for (int num : nums2) {
            if (seen[num] == 1) {
                result.push_back(num);
                seen[num] = 0;
            }
        }

        return result;
    }
};