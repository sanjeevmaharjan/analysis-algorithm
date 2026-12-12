/**
 * @file climbing_stairs.cpp
 * @brief LeetCode 70: Climbing Stairs.
 *
 * Problem: Climbing Stairs
 * Difficulty: Easy
 * URL: https://leetcode.com/problems/climbing-stairs/
 *
 * You are climbing a staircase. It takes n steps to reach the top.
 *
 * Each time you can either climb 1 or 2 steps. In how many distinct ways can you climb to the top?
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 2
 * Output: 2
 * Explanation: There are two ways to climb to the top.
 * 1. 1 step + 1 step
 * 2. 2 steps
 *
 * Example 2:
 *
 * Input: n = 3
 * Output: 3
 * Explanation: There are three ways to climb to the top.
 * 1. 1 step + 1 step + 1 step
 * 2. 1 step + 2 steps
 * 3. 2 steps + 1 step
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= n <= 45
 */

#include <string>
#include <vector>

/**
 * Distinct way to get to i-th stair is through:
 *
 * first way is [i-1] + 1 = dp[i-1] distinct ways
 * second way is [i-2] + 2 = dp[i-2] distinct ways
 *      ignore [i-2] + 1 + 1 because it is covered in dp[i-1] already
 *
 * So, dp[i] = first way + second way = dp[i-1] + dp[i-2]
 *
 * And base cases are:
 *  dp[0] = 1 way (if started at 0)
 *  dp[1] = 1 way (if started at 0 and took 1 step)
 *
 */
class Solution
{
public:
    int climbStairs(int n) // 1 <= n <= 45 is the constraint
    {
        // base cases
        if (n < 2) return 1;

        int ith;
        for (
            int minus1 = 1, minus2 = 1, i = 2;  // Initial case is dp[2] = dp[1] + dp[0]
            i <= n;
            ++i, minus1 = minus2, minus2 = ith) // values for the next loop
        {
            ith = minus1 + minus2;
        }

        return ith;
    }
};
