/**
 * @file number_of_digit_one.cpp
 * @brief Unit tests for LeetCode 233: Number of Digit One.
 *
 * Problem: Number of Digit One
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/number-of-digit-one/
 *
 * Given an integer n, count the total number of digit 1 appearing in all non-negative integers less than or equal to n.
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 13
 * Output: 6
 *
 * Example 2:
 *
 * Input: n = 0
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= n <= 109
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/14_bitmask_digit_dp/number_of_digit_one.cpp"

int main() {
    Solution solution;
    assert(solution.countDigitOne(13)==6); assert(solution.countDigitOne(0)==0); assert(solution.countDigitOne(100)==21);
    return 0;
}
