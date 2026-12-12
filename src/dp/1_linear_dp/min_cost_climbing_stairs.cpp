/**
 * @file min_cost_climbing_stairs.cpp
 * @brief LeetCode 746: Min Cost Climbing Stairs.
 *
 * Problem: Min Cost Climbing Stairs
 * Difficulty: Easy
 * URL: https://leetcode.com/problems/min-cost-climbing-stairs/
 *
 * You are given an integer array cost where cost[i] is the cost of ith step on a staircase.
 *
 * Once you pay the cost, you can either climb one or two steps.
 *
 * You can either start from the step with index 0, or the step with index 1.
 *
 * Return the minimum cost to reach the top of the staircase, which is the position just past the last step (index cost.length).
 *
 *  
 *
 * Example 1:
 *
 * Input: cost = [10,15,20]
 * Output: 15
 * Explanation: You will start at index 1.
 * - Pay 15 and climb two steps to reach the top.
 * The total cost is 15.
 *
 * Example 2:
 *
 * Input: cost = [1,100,1,1,1,100,1,1,100,1]
 * Output: 6
 * Explanation: You will start at index 0.
 * - Pay 1 and climb two steps to reach index 2.
 * - Pay 1 and climb two steps to reach index 4.
 * - Pay 1 and climb two steps to reach index 6.
 * - Pay 1 and climb one step to reach index 7.
 * - Pay 1 and climb two steps to reach index 9.
 * - Pay 1 and climb one step to reach the top.
 * The total cost is 6.
 *
 *  
 *
 * Constraints:
 *
 * - 2 <= cost.length <= 1000
 *
 * - 0 <= cost[i] <= 999
 */

#include <string>
#include <vector>

/**
 * Cost for the i-th step is either:
 *
 * first way: [i-1] + 1 steps = dp[i-1] + cost[i]
 * second way: [i-2] + 2 steps = dp[i-2] + cost[i]
 *
 * Choice is which ever's the minimum. You can add cost[i] before or after finding out the minimum cost of last step.
 *
 * So, dp[i] = min(dp[i-1], dp[i-2]) + cost[i]
 *
 * Base case:
 *
 * dp[0] = cost[0] (If start at 0, initial cost is 0)
 * dp[1] = cost[1] (If start at 1, initial cost is still 0)
 *
 * Final step:
 * Cost for top of staircase is not given, so assumed to be zero.
 * dp[top] = dp[n] = min(dp[n-1], dp[n-2])
 */
class Solution
{
public:
    int minCostClimbingStairs(std::vector<int> &cost) // 2 <= cost.length <= 1000 and 0 <= cost[i] <= 999
    {
        size_t n = cost.size();

        // base cases
        if (n < 1)
            return 0;

        int ith, minus1 = cost[1], minus2 = cost[0];
        for (
            int i = 2; // Initial case is dp[2] = min(dp[1], dp[0]) + cost[2]
            i < n;
            minus2 = minus1, minus1 = ith, ++i)
        {
            ith = std::min(minus1, minus2) + cost[i];
        }

        return std::min(minus1, minus2);
    }
};
