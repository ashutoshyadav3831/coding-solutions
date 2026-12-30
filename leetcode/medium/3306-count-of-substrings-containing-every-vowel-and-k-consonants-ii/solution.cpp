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