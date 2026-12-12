/**
 * @file delete_operation_for_two_strings.cpp
 * @brief Unit tests for LeetCode 583: Delete Operation for Two Strings.
 *
 * Problem: Delete Operation for Two Strings
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/delete-operation-for-two-strings/
 *
 * Given two strings word1 and word2, return the minimum number of steps required to make word1 and word2 the same.
 *
 * In one step, you can delete exactly one character in either string.
 *
 *  
 *
 * Example 1:
 *
 * Input: word1 = "sea", word2 = "eat"
 * Output: 2
 * Explanation: You need one step to make "sea" to "ea" and another step to make "eat" to "ea".
 *
 * Example 2:
 *
 * Input: word1 = "leetcode", word2 = "etco"
 * Output: 4
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= word1.length, word2.length <= 500
 *
 * - word1 and word2 consist of only lowercase English letters.
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/8_two_strings/delete_operation_for_two_strings.cpp"

int main() {
    Solution solution;
    assert(solution.minDistance("sea","eat")==2); assert(solution.minDistance("leetcode","etco")==4);
    return 0;
}
