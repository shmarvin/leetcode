// 1056. Confusing Number
// https://leetcode.com/problems/confusing-number/
// Difficulty: Easy

class Solution {
public:
    bool confusingNumber(int n) {
        /*
        palindrome
        */
        int map[] = {0, 1, -1, -1, -1, -1, 9, -1, 8, 6};

        int ans = 0;
        int num = n;
        while (num > 0) {
            int flipDigit = map[num % 10];
            if (flipDigit == -1) return false;
            ans += flipDigit;
            ans *= 10;
            num /= 10;
        }

        ans /= 10;
        return ans != n;
    }
};