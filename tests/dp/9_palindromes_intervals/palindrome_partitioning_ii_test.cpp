/**
 * @file palindrome_partitioning_ii_test.cpp
 * @brief Unit tests for LeetCode 132: Palindrome Partitioning II.
 *
 * Problem: Palindrome Partitioning II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/palindrome-partitioning-ii/
 *
 * Given a string s, partition s such that every substring of the partition is a palindrome. Return all possible palindrome partitioning of s.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "aab"
 * Output: [["a","a","b"],["aa","b"]]
 *
 * Example 2:
 *
 * Input: s = "a"
 * Output: [["a"]]
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 16
 *
 * - s contains only lowercase English letters.
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/9_palindromes_intervals/palindrome_partitioning_ii.cpp"

int main() {
    Solution solution;
    assert(solution.minCut("aab")==1); assert(solution.minCut("a")==0); assert(solution.minCut("ab")==1);
    return 0;
}
