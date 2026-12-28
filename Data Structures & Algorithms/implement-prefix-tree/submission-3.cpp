class PrefixTree {
public:
    struct Node {
        Node *next[26] = {nullptr};
        bool isEnd;
    };

    Node *dummy;
    PrefixTree() {
        dummy = new Node();
    }
    
    void insert(string word) {
        Node *cur = dummy;
        for(char c : word)
        {
            if(!cur->next[c-'a'])
                cur->next[c-'a'] = new Node();
            cur = cur->next[c-'a'];
        }
        cur->isEnd = true;
    }
    
    bool search(string word) {
        Node *cur = dummy;
        for(char c: word)
        {
            if(cur->next[c-'a'])
                cur = cur->next[c-'a'];
            else
                return false;
        }
        return cur->isEnd;
    }
    
    bool startsWith(string prefix) {
         Node *cur = dummy;
        for(char c: prefix)
        {
            if(cur->next[c-'a'])
                cur = cur->next[c-'a'];
            else
                return false;
        }
        return true;       
    }
};
