// 249. Group Shifted Strings
// https://leetcode.com/problems/group-shifted-strings/
// Difficulty: Medium

class Solution {
private:
    // Shifts 'str' by 'num' positions. ghi, 6 -> abc
    string shiftDown(const string& str, int shift) {
        // Shift down to not deal with char overflow (z = 122, char goes -128 to 127)
        string ans = "";

        for (char c : str) {
            c -= shift;
            if (c < 'a') c += 26;
            ans += c;
        }

        return ans;
    }

public:
    vector<vector<string>> groupStrings(vector<string>& strings) {
        /*
        HashMap: string -> vector<string>
        groupName (shifted to start with A) -> list of indices of members

        move the vector<string> into the final answer
        */

        std::unordered_map<string, vector<string>> groups;

        for (string s : strings) {
            string group = shiftDown(s, s[0] - 'a');   // shift group to start with A
            groups[group].push_back(s); // add string to group
            // cout << "group " << group << " gets " << s << endl;
        }

        vector<vector<string>> finalGroups;
        for (auto& p : groups) {
            // p: <string, vector<string>>
            finalGroups.push_back(std::move(p.second));
        }

        return finalGroups;
    }
};