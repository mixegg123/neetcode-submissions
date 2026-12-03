/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        //// 第 left-1 個
        // 區間第一個
        // 區間最後一個
        // 區間後面那一個
        ListNode dummy(0, head);
        ListNode *prev = &dummy;
        //to left - 1
        for(int i = 1;i<left;i++)
            prev = prev->next;
    
        //fist
        ListNode *start = prev->next;
        ListNode *end = start;
        //last base on the right

        for(int i = left ;i<right;i++)
            end = end->next;

        //last after
        ListNode *after = end->next;
        // 標準反轉 start..end
        ListNode *prv = after, *cur = start;
        while(cur != after)
        {
            ListNode *next = cur->next;
            cur->next = prv;
            prv = cur;
            cur = next;
        }
        // left - 1 (if left == 1, it is dummy)接上新的頭
        prev->next = end;
        //ans
        return dummy.next;
    }
};