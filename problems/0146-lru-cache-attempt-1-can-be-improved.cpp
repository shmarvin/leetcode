// 146. LRU Cache
// https://leetcode.com/problems/lru-cache/
// Difficulty: Medium

class LRUCache {

/*
Data Structures:

LinkedList - to store the order of LRU. recently used = front. lru = back.
unordered_map<int (KEY), pair <Node*, int (VALUE)> > - k/v store + reference to node


FEEDBACK:
- Could try: use c++ STL <list> instead of my own linkedlist.
- USE DUMMY HEAD/TAIL NODES which never change (rather than nullptr). this is really useful for simpler logic.
*/

private:
    struct Node {
        int k;
        Node* next;
        Node* prev;
    };

    int size = 0;
    int capacity;
    Node* head = nullptr;
    Node* tail = nullptr;
    unordered_map<int, pair<Node*, int>> kvStore;

    // Move node to the front of LL
    void moveToFront(Node* node) {
        if (node == head) return;
        if (node == tail) {
            tail = node->prev;
        }
        node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;
        node->prev = nullptr;
        node->next = head;
        head->prev = node;
        head = node;
    }

public:
    LRUCache(int capacity) : capacity(capacity) {}
    
    int get(int key) {
        // See if item exists in kvStore
        // If no -> return -1
        // If yes -> return value, move Node element to front (recently used)

        if (kvStore.count(key) == 0) return -1;
        moveToFront(kvStore[key].first);
        return kvStore[key].second;
    }
    
    void put(int key, int value) {
        // If key in kvStore, modify value and move to front.
        if (kvStore.count(key)) {
            kvStore[key].second = value;
            moveToFront(kvStore[key].first);
            return;
        }
        
        // Else, create new Node and put it in front.
        Node* n = new Node{key, nullptr, nullptr};
        if (head) {
            head->prev = n;
            n->next = head;
        }
        head = n;
        ++size;
        if (size == 1) tail = n;

        // And create new kvStore element
        kvStore[key] = {n, value};

        // if > size, evict end element (lru)
        if (size > capacity) {
            // Find last element.
            Node* temp = tail;
            int evictKey = temp->k;

            // Reassign tail and delete last element.
            tail = tail->prev;
            tail->next = nullptr;
            delete temp;

            // Delete last element from map too
            kvStore.erase(evictKey);
            --size;
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */