// 487. Max Consecutive Ones II
// https://leetcode.com/problems/max-consecutive-ones-ii/
// Difficulty: Medium

class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        /*
        each "island" is a group of 1s
        can we just store each island and find the largest two adjacent ones?
        and two 0s is an island of 0?

        ALTERNATIVE SOLUTION: SLIDING WINDOW
        - keep a sliding window with at most one 0. 
        - this solution can be broadeded to max consecutive ones, flipping n 0s
        */

        // island = how many 1s in a row.
        int prevIsland = 0, currIsland = 0;
        int ans = 0; // max of curr + prev + 1

        for (int n : nums) {
            if (n == 1) {
                ++currIsland;
            } else {
                // upon new island, calculate old length.
                ans = max(ans, prevIsland + currIsland + 1);

                prevIsland = currIsland;
                currIsland = 0;
            }
        }

        ans = max(ans, prevIsland + currIsland + 1);
        return  std::min(ans, (int)nums.size());
    }
};