class Solution {
public:
    string reverseOnlyLetters(string s) {
        int left = 0;
        int right = static_cast<int>(s.size()) - 1;

        while (left < right) {
            while (left < right && !isalpha(static_cast<unsigned char>(s[left]))) {
                ++left;
            }
            while (left < right && !isalpha(static_cast<unsigned char>(s[right]))) {
                --right;
            }
            if (left < right) {
                char temp = s[left];
                s[left] = s[right];
                s[right] = temp;
                ++left;
                --right;
            }
        }

        return s;
    }
};