class LRUCache {
public:

    struct Node{
        int key;
        int val;
        Node *next;
        Node *prev;
        Node(int k, int v):key(k), val(v), next(nullptr), prev(nullptr) {}
    };
    int cap;
    Node *left;
    Node *right;
    unordered_map<int, Node*> record;

    LRUCache(int capacity) {
        left = new Node(0,0);
        right = new Node(0,0);
        left->next = right;
        right->prev= left;
        cap = capacity;
    }
    
    int get(int key) {
        if(record.find(key) != record.end())
        {
            Node *cur = record[key];
            int val = cur->val;
            remove(cur);
            insert(cur);
            return val;
        }
        return -1;
    }
    
    void put(int key, int value) {
        if(record.find(key) != record.end())
        {
            Node *cur = record[key];
            cur->val = value;
            remove(cur);
            insert(cur);
        } else {
            Node *update = new Node(key, value);
            insert(update);
            record[key] = update;
         }

        if(record.size() > cap)
        {
            Node *lru = left->next;
            remove(lru);
            record.erase(lru->key);
            delete lru;
        }
    }

    //remove
    void remove (Node *node)
    {
        Node *prev = node->prev;
        Node *next = node->next;
        prev->next = next;
        next->prev = prev;
    }

    //insert to R (lru put the most right)
    void insert(Node *node)
    {
        Node *prev = right->prev;
        //l x x o r
        node->next = right;
        node->prev= prev;
        prev->next = node;
        right->prev = node;
    }
};
