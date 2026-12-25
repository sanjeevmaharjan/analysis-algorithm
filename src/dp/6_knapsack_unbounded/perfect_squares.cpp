/**
 * @file perfect_squares.cpp
 * @brief LeetCode 279: Perfect Squares.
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

#include <string>
#include <vector>
#include <algorithm>

/**
 * Coin change where the denominations are the perfect squares
 * 1, 4, 9, 16, ... and every amount is reachable (1 is a square).
 *
 * State:     dp[i] = least number of perfect squares that sum to i
 *            (i from 0 to n).
 * Recurrence: dp[i] = 1 + min(dp[i - s*s]) over every s with s*s <= i:
 *            the last square used is some s*s, and before it we made
 *            i - s*s with as few squares as possible. i is filled
 *            ASCENDING, so dp[i - s*s] is already final and may end
 *            with the same square again - squares are reusable,
 *            which is the unbounded knapsack rule.
 * Base case: dp[0] = 0 (no squares sum to 0).
 * Answer:    dp[n].
 *
 * Example: n = 12.
 *          dp = [0, 1, 2, 3, 1, 2, 3, 4, 2, 1, 2, 3, 3]
 *          for i = 0..12, so dp[12] = 3 (4 + 4 + 4) -> answer 3.
 */
class Solution
{
public:
    int numSquares(int n)
    {
        std::vector<int> dp(n + 1, 0);

        // Ascending: squares may be reused without limit.
        for (int i = 1; i <= n; ++i)
        {
            dp[i] = i; // worst case: all 1s
            for (int s = 1; s * s <= i; ++s)
            {
                dp[i] = std::min(dp[i], dp[i - s * s] + 1);
            }
        }

        return dp[n];
    }
};
