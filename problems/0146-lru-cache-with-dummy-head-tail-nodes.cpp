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

        Node() : k(0), next(nullptr), prev(nullptr) {}
        Node(int k, Node* n, Node* p) : k(k), next(n), prev(p) {}
    };

    int size = 0;
    int capacity;
    // Head + Tail have DUMMY nodes for simpler usage
    Node* head = new Node();
    Node* tail = new Node();
    unordered_map<int, pair<Node*, int>> kvStore;

    // Insert disconnected node n to front of linkedlist (after dummy head)
    void insertToFront(Node* n) {
        n->next = head->next;
        head->next->prev = n;
        n->prev = head;
        head->next = n;
    }

    // Move node to the front of LL
    void moveToFront(Node* n) {
        // Pop out n, rewire the two nodes around n.
        n->prev->next = n->next;
        n->next->prev = n->prev;

        // Attach n to front (right after head)
        insertToFront(n);
    }

public:
    LRUCache(int capacity) : capacity(capacity) {
        head->next = tail;
        tail->next = head;
    }
    
    int get(int key) {
        // Check if key exists
        if (kvStore.count(key) == 0) return -1;

        // Move Node element to front and return value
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
        
        // create new Node
        Node* n = new Node(key, nullptr, nullptr);
        insertToFront(n);
        kvStore[key] = {n, value};
        ++size;

        // if size > capacity, evict last element (lru)
        if (size > capacity) {
            // last element
            Node* temp = tail->prev;

            // reassign tail
            tail->prev = temp->prev;
            tail->prev->next = tail;

            // delete last element
            kvStore.erase(temp->k);
            delete temp;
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