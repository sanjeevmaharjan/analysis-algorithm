/**
 * @file house_robber.cpp
 * @brief LeetCode 198: House Robber.
 *
 * Problem: House Robber
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/house-robber/
 *
 * You are a professional robber planning to rob houses along a street. Each house has a certain amount of money stashed, the only constraint stopping you from robbing each of them is that adjacent houses have security systems connected and it will automatically contact the police if two adjacent houses were broken into on the same night.
 *
 * Given an integer array nums representing the amount of money of each house, return the maximum amount of money you can rob tonight without alerting the police.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [1,2,3,1]
 * Output: 4
 * Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
 * Total amount you can rob = 1 + 3 = 4.
 *
 * Example 2:
 *
 * Input: nums = [2,7,9,3,1]
 * Output: 12
 * Explanation: Rob house 1 (money = 2), rob house 3 (money = 9) and rob house 5 (money = 1).
 * Total amount you can rob = 2 + 9 + 1 = 12.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 100
 *
 * - 0 <= nums[i] <= 400
 */

#include <string>
#include <vector>

/**
 * At i-th house,
 *
 * If you rob the i-th house: Money = dp[i-2] + nums[i]
 * If you skip the i-th house: Money = dp[i-1]
 *
 * Choice is whichever's the maximum.
 *
 * So, dp[i] = max(dp[i-2] + nums[i], dp[i-1])
 *
 * Base case:
 * dp[0] = nums[0]
 * dp[1] = max(dp[0], nums[1])
 */
class Solution
{
public:
    int rob(std::vector<int> &nums)
    {
        size_t n = nums.size();

        // Initial case is dp[2] = max(dp[0] + nums[2], dp[1])
        int minus2 = nums[0]; // Initialized to dp[0]
        if (n == 1)
            return minus2; // base case #1

        int minus1 = std::max(minus2, nums[1]); // Initialized to dp[1]
        if (n == 2)
            return minus1; // base case #2

        int ith;
        for (int i = 2; i < n; ++i, minus2 = minus1, minus1 = ith)
        {
            ith = std::max(minus2 + nums[i], minus1);
        }

        return ith;
    }
};
