// 760. Find Anagram Mappings
// https://leetcode.com/problems/find-anagram-mappings/
// Difficulty: Easy

class Solution {
public:
    vector<int> anagramMappings(vector<int>& nums1, vector<int>& nums2) {
        // Add nums2 values to a hashmap
        std::unordered_map<int, int> mappings;
        for (size_t i = 0; i < nums2.size(); ++i) {
            // key: num
            // value: nums2 index
            mappings[nums2[i]] = i;
        }

        // Fetch corresponding nums2 index into answer vector
        vector<int> ans(nums1.size());
        for (size_t i = 0; i < nums1.size(); ++i) {
            // key: index in nums1
            // value: index in nums2
            ans[i] = mappings[nums1[i]];
        }

        return ans;
    }
};