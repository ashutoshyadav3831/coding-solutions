# Intersection of Two Arrays

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green)

## Problem

Given two integer arrays `nums1` and `nums2`, return *an array of their intersection*. Each element in the result must be **unique** and you may return the result in **any order**.

 

Original
C++
 **Example 1:** 

```
Input: nums1 = [1,2,2,1], nums2 = [2,2]
Output: [2]

```

 **Example 2:** 

```
Input: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
Output: [9,4]
Explanation: [4,9] is also accepted.

```

 

 **Constraints:** 

- `1 <= nums1.length, nums2.length <= 1000`
- `0 <= nums1[i], nums2[i] <= 1000`

## Solution

**Language:** C++  
**Runtime:** 0 ms (beats 100.00%)  
**Memory:** 14.2 MB (beats 58.60%)  
**Submitted:** 2026-12-17T19:00:40.898Z  

```cpp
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
```

---

[View on LeetCode](https://leetcode.com/problems/intersection-of-two-arrays/)