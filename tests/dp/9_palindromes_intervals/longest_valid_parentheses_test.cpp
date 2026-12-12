/**
 * @file longest_valid_parentheses.cpp
 * @brief Unit tests for LeetCode 32: Longest Valid Parentheses.
 *
 * Problem: Longest Valid Parentheses
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/longest-valid-parentheses/
 *
 * Given a string containing just the characters '(' and ')', return the length of the longest valid (well-formed) parentheses substring.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "(()"
 * Output: 2
 * Explanation: The longest valid parentheses substring is "()".
 *
 * Example 2:
 *
 * Input: s = ")()())"
 * Output: 4
 * Explanation: The longest valid parentheses substring is "()()".
 *
 * Example 3:
 *
 * Input: s = ""
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= s.length <= 3 * 104
 *
 * - s[i] is '(', or ')'.
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/9_palindromes_intervals/longest_valid_parentheses.cpp"

int main() {
    Solution solution;
    assert(solution.longestValidParentheses("(()")==2); assert(solution.longestValidParentheses(")()())") ==4); assert(solution.longestValidParentheses("")==0);
    return 0;
}
