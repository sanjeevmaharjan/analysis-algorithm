/**
 * @file merge_sort_test.cpp
 * @author Sanjeev Maharjan
 * @brief Unit tests for the merge sort implementation.
 */

#include <gtest/gtest.h>

#include <vector>

#include "../src/merge_sort/mergesort.cpp"

TEST(MergeSortTest, sortsEmptyAndSingleElementArrays) {
    std::vector<int> empty;
    merge_sort::mergeSort(empty);
    EXPECT_TRUE(empty.empty());

    std::vector<int> single{42};
    merge_sort::mergeSort(single);
    EXPECT_EQ(single, (std::vector<int>{42}));
}

TEST(MergeSortTest, sortsMixedValuesDuplicatesAndReversedArrays) {
    std::vector<int> mixed{9, -3, 0, 9, 5, -8, 5};
    merge_sort::mergeSort(mixed);
    EXPECT_EQ(mixed, (std::vector<int>{-8, -3, 0, 5, 5, 9, 9}));

    std::vector<int> reversed{5, 4, 3, 2, 1};
    merge_sort::mergeSort(reversed);
    EXPECT_EQ(reversed, (std::vector<int>{1, 2, 3, 4, 5}));

    std::vector<int> sorted{1, 2, 3, 4};
    merge_sort::mergeSort(sorted);
    EXPECT_EQ(sorted, (std::vector<int>{1, 2, 3, 4}));
}

TEST(MergeSortTest, supportsSortingARange) {
    std::vector<int> values{8, 3, 1, 7, 6, 2, 5};
    merge_sort::mergeSort(values, 1, 6);
    EXPECT_EQ(values, (std::vector<int>{8, 1, 2, 3, 6, 7, 5}));
}
