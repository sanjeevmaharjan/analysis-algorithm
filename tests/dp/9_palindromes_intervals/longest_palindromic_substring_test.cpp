/**
 * @file longest_palindromic_substring.cpp
 * @brief Unit tests for LeetCode 5: Longest Palindromic Substring.
 *
 * Problem: Longest Palindromic Substring
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/longest-palindromic-substring/
 *
 * Given a string s, return the longest palindromic substring in s.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "babad"
 * Output: "bab"
 * Explanation: "aba" is also a valid answer.
 *
 * Example 2:
 *
 * Input: s = "cbbd"
 * Output: "bb"
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 1000
 *
 * - s consist of only digits and English letters.
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/9_palindromes_intervals/longest_palindromic_substring.cpp"

int main() {
    Solution solution;
    assert(solution.longestPalindrome("babad")=="bab" || solution.longestPalindrome("babad")=="aba"); assert(solution.longestPalindrome("cbbd")=="bb");
    return 0;
}
