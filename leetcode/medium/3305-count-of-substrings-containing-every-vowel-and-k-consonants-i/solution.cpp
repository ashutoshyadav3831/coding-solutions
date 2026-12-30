class Solution {
public:
    int countOfSubstrings(string word, int k) {
        int n = static_cast<int>(word.size());
        int ans = 0;

        auto vowelIndex = [](char c) -> int {
            if (c == 'a') return 0;
            if (c == 'e') return 1;
            if (c == 'i') return 2;
            if (c == 'o') return 3;
            if (c == 'u') return 4;
            return -1;
        };

        for (int i = 0; i < n; ++i) {
            int vowelFreq[5] = {0, 0, 0, 0, 0};
            int distinctVowels = 0;
            int consonants = 0;

            for (int j = i; j < n; ++j) {
                int idx = vowelIndex(word[j]);
                if (idx != -1) {
                    if (vowelFreq[idx] == 0) {
                        ++distinctVowels;
                    }
                    ++vowelFreq[idx];
                } else {
                    ++consonants;
                }

                if (consonants > k) {
                    break;
                }
                if (distinctVowels == 5 && consonants == k) {
                    ++ans;
                }
            }
        }

        return ans;
    }
};