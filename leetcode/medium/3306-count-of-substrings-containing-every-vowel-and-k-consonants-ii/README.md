# Count of Substrings Containing Every Vowel and K Consonants II

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

You are given a string `word` and a **non-negative** integer `k`.

Return the total number of substrings of `word` that contain every vowel (`'a'`, `'e'`, `'i'`, `'o'`, and `'u'`) **at least** once and **exactly** `k` consonants.

 

Original
C++
 **Example 1:** 

 **Input:** word = "aeioqq", k = 1

 **Output:** 0

 **Explanation:** 

There is no substring with every vowel.

 **Example 2:** 

 **Input:** word = "aeiou", k = 0

 **Output:** 1

 **Explanation:** 

The only substring with every vowel and zero consonants is `word[0..4]`, which is `"aeiou"`.

 **Example 3:** 

 **Input:** word = "ieaouqqieaouqq", k = 1

 **Output:** 3

 **Explanation:** 

The substrings with every vowel and one consonant are:

- `word[0..5]`, which is `"ieaouq"`.
- `word[6..11]`, which is `"qieaou"`.
- `word[7..12]`, which is `"ieaouq"`.

 

 **Constraints:** 

- `5 <= word.length <= 2 * 105`
- `word` consists only of lowercase English letters.
- `0 <= k <= word.length - 5`

## Solution

**Language:** C++  
**Runtime:** 126 ms (beats 82.38%)  
**Memory:** 30.5 MB (beats 91.90%)  
**Submitted:** 2026-12-30T17:40:31.957Z  

```cpp
class Solution {
public:
    long long countOfSubstrings(string word, int k) {
        return countAtLeast(word, k) - countAtLeast(word, k + 1);
    }

private:
    long long countAtLeast(const string& word, int k) {
        int n = static_cast<int>(word.size());
        long long ans = 0;

        int vowelFreq[5] = {0, 0, 0, 0, 0};
        int distinctVowels = 0;
        int consonants = 0;

        auto vowelIndex = [](char c) -> int {
            if (c == 'a') return 0;
            if (c == 'e') return 1;
            if (c == 'i') return 2;
            if (c == 'o') return 3;
            if (c == 'u') return 4;
            return -1;
        };

        int left = 0;
        for (int right = 0; right < n; ++right) {
            int idx = vowelIndex(word[right]);
            if (idx != -1) {
                if (vowelFreq[idx] == 0) {
                    ++distinctVowels;
                }
                ++vowelFreq[idx];
            } else {
                ++consonants;
            }

            while (distinctVowels == 5 && consonants >= k) {
                ans += (n - right);

                int lIdx = vowelIndex(word[left]);
                if (lIdx != -1) {
                    --vowelFreq[lIdx];
                    if (vowelFreq[lIdx] == 0) {
                        --distinctVowels;
                    }
                } else {
                    --consonants;
                }
                ++left;
            }
        }

        return ans;
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/count-of-substrings-containing-every-vowel-and-k-consonants-ii/)