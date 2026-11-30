// 1396. Design Underground System
// https://leetcode.com/problems/design-underground-system/
// Difficulty: Medium

class UndergroundSystem {

/*
Clarify Requirements:
- Assume it's impossible for a customer to checkIn to two places? or should I assume that the second place overrides the first? (e.g. checked-in, then left and walked to another station)
- Assume it's impossible for a customer to checkOut twice, with no checkIn in between?
- Events happen in order? i.e. once a customer does something at time t1, then all future commands must have time >= t1?
    - I believe so, because that's what makes getAverageTime work.
- error handling? e.g. non-existent getAverageTime

DATA STRUCTURES:
- DS for storing registered times/trips between two stations.
- hashmap from stations to average time. 
- thinking of unordered_map<pair<string, string>, pair<int, int>> 
    - needs a custom hash function for pair. can do a XOR b<<1 (p.first ^ p.second<<1)
- easier: do unordered_map<string, unordered_map<string, pair<int, int>>

Time and Space Complexity:
Let N = # times checkIn/checkOut are called
Let M = # times getAverageTime is called

Time: N + M

Space: N

AI REVIEW FEEDBACK:
- beware of integer overflow when holding pair<sum, avg>. with 10^6 operations, this can definitely overflow. solution: use long long
- for consistency, i could use pairwise reference OR structured bindings in each place, rather than switching it up. I just did both for practice, no big deal.
- iterator to pair: instead of (*it).second, do it->second. 
- static_cast<double>(a) / b == (double)a / b == (double)a/(double)b
- use .at() when you KNOW something exists. [] = get element OR create. .at() = get element (and throw error if DNE)
- Better complexity analysis: 
    Time: break it down per function.
        each function is O(1)
    Space: break it down by data stored
        checkedInMap stores C entries, where C is number of checkins
        stationTimes stores R entries, where R is number of completed routes.
        total: C + R
*/

// Key: station FROM.
// Value: station TO -> pair<sum of times, count of times>
// avg is calculated in function.
unordered_map<string, unordered_map<string, pair<int, int>>> stationTimes;

// Key: customer ID
// Value: pair<stationName checked in, time checked in>
unordered_map<int, pair<string, int>> checkedInMap;

public:
    UndergroundSystem() {
        
    }
    
    void checkIn(int id, string stationName, int t) {
        checkedInMap[id] = {stationName, t};
    }
    
    void checkOut(int id, string stationName, int t) {
        // 1. Update stationTimes to reflect travel.

        // pair<string, int>& checkedIn = checkedInMap[id];
        // Structured binding - same use as pair, but custom var names.
        auto& [startStation, startTime] = checkedInMap[id];

        // if (startStation == "") return; // not found; (never checked in)

        int tripTime = t - startTime;
        pair<int, int>& avgPair = stationTimes[startStation][stationName];
        avgPair.first += tripTime;
        avgPair.second += 1;

        // 2. Remove from checkedInMap
        checkedInMap.erase(id);
    }
    
    double getAverageTime(string startStation, string endStation) {
        // No error handling, simple
        auto& avgPair = stationTimes[startStation][endStation];
        return (double)avgPair.first / (double)avgPair.second;

        // With error handling: no such startStation->endStation ever registered.

        // // startIt: iterator to a pair <string, umap<string, pair<int, int>>>
        // auto startIt = stationTimes.find(startStation);
        // if (startIt == stationTimes.end()) return -1;

        // // pairIt: iterator to a pair <string, pair<int, int>>
        // auto pairIt = (*startIt).second.find(endStation);
        // if (pairIt == (*startIt).second.end()) return -1;

        // auto& [sum, count] = (*pairIt).second;
        // return (double)sum/(double)count;
    }
};

/**
 * Your UndergroundSystem object will be instantiated and called as such:
 * UndergroundSystem* obj = new UndergroundSystem();
 * obj->checkIn(id,stationName,t);
 * obj->checkOut(id,stationName,t);
 * double param_3 = obj->getAverageTime(startStation,endStation);
 */