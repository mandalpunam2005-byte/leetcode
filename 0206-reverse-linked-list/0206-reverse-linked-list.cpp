class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;

        while (curr != nullptr) {
            ListNode* nextTemp = curr->next; // Store next node
            curr->next = prev;              // Reverse current node's pointer
            prev = curr;                    // Move prev one step forward
            curr = nextTemp;                // Move curr one step forward
        }

        return prev; // prev becomes the new head of the reversed list
    }
};