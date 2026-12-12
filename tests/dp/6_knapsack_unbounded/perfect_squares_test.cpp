/**
 * @file perfect_squares.cpp
 * @brief Unit tests for LeetCode 279: Perfect Squares.
 *
 * Problem: Perfect Squares
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/perfect-squares/
 *
 * Given an integer n, return the least number of perfect square numbers that sum to n.
 *
 * A perfect square is an integer that is the square of an integer; in other words, it is the product of some integer with itself. For example, 1, 4, 9, and 16 are perfect squares while 3 and 11 are not.
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 12
 * Output: 3
 * Explanation: 12 = 4 + 4 + 4.
 *
 * Example 2:
 *
 * Input: n = 13
 * Output: 2
 * Explanation: 13 = 4 + 9.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= n <= 104
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/6_knapsack_unbounded/perfect_squares.cpp"

int main() {
    Solution solution;
    assert(solution.numSquares(12)==3); assert(solution.numSquares(13)==2); assert(solution.numSquares(1)==1);
    return 0;
}
