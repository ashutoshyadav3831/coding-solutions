class Solution {
public:
    vector<string> buildArray(vector<int>& target, int n) {
        vector<string> ops;
        int curr = 1;
        int i = 0;

        while (i < static_cast<int>(target.size()) && curr <= n) {
            ops.push_back("Push");
            if (curr == target[i]) {
                ++i;
            } else {
                ops.push_back("Pop");
            }
            ++curr;
        }

        return ops;
    }
};