// 249. Group Shifted Strings
// https://leetcode.com/problems/group-shifted-strings/
// Difficulty: Medium

class Solution {
private:
    // SHIFT DOWN: ghi 6 -> abc
    // Mindful of char overflow (z = 122, char goes -128 to 127)
    string shiftDown(string str, int shift) {
        for (char& c : str) {
            c -= shift;
            if (c < 'a') c += 26;
        }
        return str;
    }

public:
    vector<vector<string>> groupStrings(vector<string>& strings) {
        /*
        HashMap: string -> vector<string>
        groupName (shifted to start with A) -> list of indices of members

        move the vector<string> into the final answer

        N = length(strings), M = length(str), G = num groups
        Time: O(N*M + G) -> O(N*M) // G is constant and <= N so gets ignored
        Space: O(N*M)
        */

        std::unordered_map<string, vector<string>> groups;

        for (const string& s : strings) {
            string group = shiftDown(s, s[0] - 'a');    // shift to start with A
            groups[group].push_back(s);
        }

        vector<vector<string>> finalGroups;
        for (auto& p : groups) {
            finalGroups.push_back(std::move(p.second));
        }

        return finalGroups;
    }
};