/**
 * @file palindromic_substrings.cpp
 * @brief Unit tests for LeetCode 647: Palindromic Substrings.
 *
 * Problem: Palindromic Substrings
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/palindromic-substrings/
 *
 * Given a string s, return the number of palindromic substrings in it.
 *
 * A string is a palindrome when it reads the same backward as forward.
 *
 * A substring is a contiguous sequence of characters within the string.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "abc"
 * Output: 3
 * Explanation: Three palindromic strings: "a", "b", "c".
 *
 * Example 2:
 *
 * Input: s = "aaa"
 * Output: 6
 * Explanation: Six palindromic strings: "a", "a", "a", "aa", "aa", "aaa".
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 1000
 *
 * - s consists of lowercase English letters.
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/9_palindromes_intervals/palindromic_substrings.cpp"

int main() {
    Solution solution;
    assert(solution.countSubstrings("abc")==3); assert(solution.countSubstrings("aaa")==6);
    return 0;
}
