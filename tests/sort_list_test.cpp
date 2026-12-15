/**
 * @file sort_list_test.cpp
 * @author Sanjeev Maharjan
 * @brief Test suite for Leetcode 148: Sort List.
 *
 * Verifies mergesort-based sorting of a singly linked list, including
 * empty and single-node lists, duplicates, and reversed input.
 */

#include <gtest/gtest.h>
#include <initializer_list>
#include <vector>

#include "../src/data_structure/linked_list.h"
#include "../src/sort_list.cpp"

namespace {
ListNode* buildList(std::initializer_list<int> values) {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;

    for (int value : values) {
        ListNode* node = new ListNode(value);
        if (head == nullptr) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    return head;
}

std::vector<int> toVector(ListNode* head) {
    std::vector<int> values;
    while (head != nullptr) {
        values.push_back(head->val);
        head = head->next;
    }
    return values;
}

void deleteList(ListNode* head) {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}
}  // namespace

TEST(SortListTest, sortsLeetcodeExamples) {
    Solution solution;

    ListNode* sorted1 = solution.sortList(buildList({4, 2, 1, 3}));
    EXPECT_EQ(toVector(sorted1), (std::vector<int>{1, 2, 3, 4}));
    deleteList(sorted1);

    ListNode* sorted2 = solution.sortList(buildList({-1, 5, 3, 4, 0}));
    EXPECT_EQ(toVector(sorted2), (std::vector<int>{-1, 0, 3, 4, 5}));
    deleteList(sorted2);

    ListNode* sorted3 = solution.sortList(buildList({}));
    EXPECT_TRUE(toVector(sorted3).empty());
    deleteList(sorted3);
}

TEST(SortListTest, sortsEmptySingleAndTwoElementLists) {
    Solution solution;

    ListNode* sorted1 = solution.sortList(buildList({1}));
    EXPECT_EQ(toVector(sorted1), (std::vector<int>{1}));
    deleteList(sorted1);

    ListNode* sorted2 = solution.sortList(buildList({2, 1}));
    EXPECT_EQ(toVector(sorted2), (std::vector<int>{1, 2}));
    deleteList(sorted2);

    ListNode* sorted3 = solution.sortList(buildList({1, 2}));
    EXPECT_EQ(toVector(sorted3), (std::vector<int>{1, 2}));
    deleteList(sorted3);
}

TEST(SortListTest, sortsAlreadySortedReversedAndDuplicates) {
    Solution solution;

    ListNode* sorted1 = solution.sortList(buildList({1, 2, 3, 4, 5}));
    EXPECT_EQ(toVector(sorted1), (std::vector<int>{1, 2, 3, 4, 5}));
    deleteList(sorted1);

    ListNode* sorted2 = solution.sortList(buildList({5, 4, 3, 2, 1}));
    EXPECT_EQ(toVector(sorted2), (std::vector<int>{1, 2, 3, 4, 5}));
    deleteList(sorted2);

    ListNode* sorted3 = solution.sortList(buildList({3, 1, 3, 1, 3}));
    EXPECT_EQ(toVector(sorted3), (std::vector<int>{1, 1, 3, 3, 3}));
    deleteList(sorted3);

    ListNode* sorted4 = solution.sortList(buildList({7, 7, 7, 7}));
    EXPECT_EQ(toVector(sorted4), (std::vector<int>{7, 7, 7, 7}));
    deleteList(sorted4);
}

TEST(SortListTest, sortsLargerShuffledListWithNegatives) {
    Solution solution;

    ListNode* sorted = solution.sortList(
        buildList({9, -3, 5, 0, 5, -3, 12, 7, 1, -8, 4, 4, 2, 6, -1}));
    EXPECT_EQ(toVector(sorted),
              (std::vector<int>{-8, -3, -3, -1, 0, 1, 2, 4, 4, 5, 5, 6, 7, 9, 12}));
    deleteList(sorted);
}
