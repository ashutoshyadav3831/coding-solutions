# Sort an Array

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an array of integers `nums`, sort the array in ascending order and return it.

You must solve the problem **without using any built-in** functions in `O(nlog(n))` time complexity and with the smallest space complexity possible.

 

Original
C++
 **Example 1:** 

```
Input: nums = [5,2,3,1]
Output: [1,2,3,5]
Explanation: After sorting the array, the positions of some numbers are not changed (for example, 2 and 3), while the positions of other numbers are changed (for example, 1 and 5).

```

 **Example 2:** 

```
Input: nums = [5,1,1,2,0,0]
Output: [0,0,1,1,2,5]
Explanation: Note that the values of nums are not necessarily unique.

```

 

 **Constraints:** 

- `1 <= nums.length <= 5 * 104`
- `-5 *104 <= nums[i] <= 5* 104`

## Solution

**Language:** C++  
**Runtime:** 51 ms (beats 84.21%)  
**Memory:** 71 MB (beats 84.48%)  
**Submitted:** 2026-12-30T17:35:38.935Z  

```cpp
class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

        for (int i = n / 2 - 1; i >= 0; --i) {
            heapify(nums, n, i);
        }

        for (int i = n - 1; i > 0; --i) {
            int temp = nums[0];
            nums[0] = nums[i];
            nums[i] = temp;
            heapify(nums, i, 0);
        }

        return nums;
    }

private:
    void heapify(vector<int>& nums, int heapSize, int i) {
        while (true) {
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < heapSize && nums[left] > nums[largest]) {
                largest = left;
            }
            if (right < heapSize && nums[right] > nums[largest]) {
                largest = right;
            }
            if (largest == i) {
                break;
            }

            int temp = nums[i];
            nums[i] = nums[largest];
            nums[largest] = temp;
            i = largest;
        }
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/sort-an-array/)