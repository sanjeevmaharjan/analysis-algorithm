/**
 * @file sort_list.cpp
 * @author Sanjeev Maharjan
 * @brief Leetcode 148: Sort List.
 *
 * Mergesort on a singly linked list: split the list in half with
 * slow/fast pointers, sort each half recursively, then merge the two
 * sorted halves with the same merge as merge_two_sorted_lists.cpp.
 * No auxiliary array is needed because merging only rewires next
 * pointers, and the <= comparison keeps the sort stable.
 *
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n) recursion stack
 */

#include "data_structure/linked_list.h"

class Solution {
public:
    ListNode* sortList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        // Split into two halves: slow ends at the last node of the
        // first half, so the second half starts at slow->next.
        // Starting fast at head->next makes the first half the
        // shorter one when the length is odd.
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* secondHalf = slow->next;
        slow->next = nullptr;

        ListNode* left = sortList(head);
        ListNode* right = sortList(secondHalf);

        return mergeTwoLists(left, right);
    }

    // Same merge as merge_two_sorted_lists.cpp (Leetcode 21).
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;
        ListNode* currentNode = &dummy;
        ListNode* i1 = list1;
        ListNode* i2 = list2;

        while (i1 != nullptr && i2 != nullptr) {
            if (i1->val <= i2->val) {
                currentNode->next = i1;
                i1 = i1->next;
            } else {
                currentNode->next = i2;
                i2 = i2->next;
            }

            currentNode = currentNode->next;
        }

        if (i1 != nullptr) {
            currentNode->next = i1;
        }

        if (i2 != nullptr) {
            currentNode->next = i2;
        }

        return dummy.next;
    }
};
