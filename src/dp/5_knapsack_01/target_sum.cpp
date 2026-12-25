/**
 * @file target_sum.cpp
 * @brief LeetCode 494: Target Sum.
 *
 * Problem: Target Sum
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/target-sum/
 *
 * You are given an integer array nums and an integer target.
 *
 * You want to build an expression out of nums by adding one of the symbols '+' and '-' before each integer in nums and then concatenate all the integers.
 *
 * - For example, if nums = [2, 1], you can add a '+' before 2 and a '-' before 1 and concatenate them to build the expression "+2-1".
 *
 * Return the number of different expressions that you can build, which evaluates to target.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [1,1,1,1,1], target = 3
 * Output: 5
 * Explanation: There are 5 ways to assign symbols to make the sum of nums be target 3.
 * -1 + 1 + 1 + 1 + 1 = 3
 * +1 - 1 + 1 + 1 + 1 = 3
 * +1 + 1 - 1 + 1 + 1 = 3
 * +1 + 1 + 1 - 1 + 1 = 3
 * +1 + 1 + 1 + 1 - 1 = 3
 *
 * Example 2:
 *
 * Input: nums = [1], target = 1
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 20
 *
 * - 0 <= nums[i] <= 1000
 *
 * - 0 <= sum(nums[i]) <= 1000
 *
 * - -1000 <= target <= 1000
 */

#include <string>
#include <vector>
#include <numeric>

/**
 * Split nums into the '+' group P and the '-' group N. Then
 * P - N = target and P + N = total, so P = (total + target) / 2.
 * Counting sign assignments is counting subsets that sum to P:
 * a 0/1 knapsack counting problem. Impossible when total + target
 * is odd or |target| > total.
 *
 * State:     dp[s] = number of subsets of the elements seen so far
 *            that sum to s (s from 0 to P).
 * Recurrence: for each element x (elements numbered 1..n), either
 *            skip x, keeping dp[s], or take x, adding dp[s - x].
 *            s runs DESCENDING from P to x so dp[s - x] still holds
 *            the previous element's row and x is counted once only.
 *            Zeros need no special case: x = 0 doubles every dp[s],
 *            which is right, since +0 and -0 are different expressions.
 * Base case: dp[0] = 1 (the empty subset), rest 0.
 * Answer:    dp[P].
 *
 * Example: nums = [1, 1, 1, 1, 1], target = 3, total = 5, P = 4.
 *          dp after each element:
 *          [1,1,0,0,0] -> [1,2,1,0,0] -> [1,3,3,1,0]
 *          -> [1,4,6,4,1] -> [1,5,10,10,5].
 *          dp[4] = 5 -> answer 5.
 */
class Solution
{
public:
    int findTargetSumWays(std::vector<int>& nums, int target)
    {
        int total = std::accumulate(nums.begin(), nums.end(), 0);
        if ((total + target) % 2 != 0 || total + target < 0)
            return 0; // P would not be a whole, non-negative sum

        int positive = (total + target) / 2;
        std::vector<int> dp(positive + 1, 0);
        dp[0] = 1; // empty subset

        for (int x : nums)
        {
            // Descending: each element is used at most once.
            for (int s = positive; s >= x; --s)
            {
                dp[s] += dp[s - x];
            }
        }

        return dp[positive];
    }
};
