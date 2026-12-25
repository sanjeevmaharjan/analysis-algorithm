/**
 * @file partition_equal_subset_sum.cpp
 * @brief LeetCode 416: Partition Equal Subset Sum.
 *
 * Problem: Partition Equal Subset Sum
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/partition-equal-subset-sum/
 *
 * Given an integer array nums, return true if you can partition the array into two subsets such that the sum of the elements in both subsets is equal or false otherwise.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [1,5,11,5]
 * Output: true
 * Explanation: The array can be partitioned as [1, 5, 5] and [11].
 *
 * Example 2:
 *
 * Input: nums = [1,2,3,5]
 * Output: false
 * Explanation: The array cannot be partitioned into equal sum subsets.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 200
 *
 * - 1 <= nums[i] <= 100
 */

#include <string>
#include <vector>
#include <numeric>

/**
 * Equal partition means some subset sums to total / 2, so this is a
 * 0/1 knapsack reachability question with capacity target = total / 2.
 * An odd total can never split evenly.
 *
 * State:     dp[s] = true if some subset of the elements seen so far
 *            sums to s (s from 0 to target).
 * Recurrence: for each element x (elements numbered 1..n), either skip
 *            x, keeping dp[s], or take x, giving dp[s - x].
 *            s runs DESCENDING from target to x: dp[s - x] must still
 *            hold the previous element's row, otherwise x could be
 *            taken again and again within its own round (that would
 *            be unbounded knapsack, not 0/1).
 * Base case: dp[0] = true (the empty subset sums to 0), rest false.
 * Answer:    dp[target].
 *
 * Example: nums = [1, 5, 11, 5], total = 22, target = 11.
 *          Reachable sums after each element:
 *          1 -> {0, 1},  5 -> {0, 1, 5, 6},
 *          11 -> {0, 1, 5, 6, 11},  5 -> {0, 1, 5, 6, 10, 11}.
 *          dp[11] is true (subset 11, or 1 + 5 + 5) -> answer true.
 */
class Solution
{
public:
    bool canPartition(std::vector<int>& nums)
    {
        int total = std::accumulate(nums.begin(), nums.end(), 0);
        if (total % 2 != 0)
            return false; // odd total cannot split evenly

        int target = total / 2;
        std::vector<bool> dp(target + 1, false);
        dp[0] = true; // empty subset

        for (int x : nums)
        {
            // Descending: each element is used at most once.
            for (int s = target; s >= x; --s)
            {
                dp[s] = dp[s] || dp[s - x];
            }
        }

        return dp[target];
    }
};
