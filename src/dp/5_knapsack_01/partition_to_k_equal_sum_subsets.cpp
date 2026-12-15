/**
 * @file partition_to_k_equal_sum_subsets.cpp
 * @brief LeetCode 698: Partition to K Equal Sum Subsets.
 *
 * Problem: Partition to K Equal Sum Subsets
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/partition-to-k-equal-sum-subsets/
 *
 * Given an integer array nums and an integer k, return true if it is possible to divide this array into k non-empty subsets whose sums are all equal.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [4,3,2,3,5,2,1], k = 4
 * Output: true
 * Explanation: It is possible to divide it into 4 subsets (5), (1, 4), (2,3), (2,3) with equal sums.
 *
 * Example 2:
 *
 * Input: nums = [1,2,3,4], k = 3
 * Output: false
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= k <= nums.length <= 16
 *
 * - 1 <= nums[i] <= 104
 *
 * - The frequency of each element is in the range [1, 4].
 */

#include <string>
#include <vector>
#include <numeric>

/**
 * Each subset must sum to target = total / k. With n <= 16, track
 * which elements are used as a bitmask (elements numbered 1..n,
 * bit i - 1 set means element i is used) and fill subsets one at a
 * time: only the currently open subset's partial sum matters.
 *
 * State:     dp[mask] = partial sum of the currently open subset
 *            after using exactly the elements in mask, or -1 if mask
 *            cannot be arranged into completed subsets plus one
 *            open subset. Completed subsets are folded away: when
 *            the partial sum reaches target it resets to 0.
 * Recurrence: from a reachable mask, try adding any unused element
 *            x that does not overflow the open subset:
 *            dp[mask | bit] = (dp[mask] + x) % target.
 *            The % target is the reset when a subset completes.
 * Base case: dp[0] = 0 (nothing used, empty open subset).
 * Answer:    dp[full mask] == 0 - everything used and no subset
 *            left half-filled. (Impossible up front when total is
 *            not divisible by k or some element exceeds target.)
 *
 * Example: nums = [2, 1, 2, 1], k = 2, total = 6, target = 3.
 *          dp[{}] = 0; adding elements 1 and 2 (2 + 1 = 3) completes
 *          a subset, so dp[{1,2}] = 0; elements 3 and 4 (2 + 1 = 3)
 *          complete the second, so dp[{1,2,3,4}] = 0 -> answer true.
 */
class Solution
{
public:
    bool canPartitionKSubsets(std::vector<int>& nums, int k)
    {
        int n = nums.size();
        int total = std::accumulate(nums.begin(), nums.end(), 0);
        if (total % k != 0)
            return false;

        int target = total / k;
        for (int x : nums)
        {
            if (x > target)
                return false; // one element alone overflows a subset
        }

        int full = (1 << n) - 1;
        std::vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask <= full; ++mask)
        {
            if (dp[mask] < 0)
                continue; // unreachable arrangement

            for (int i = 0; i < n; ++i)
            {
                if (mask & (1 << i))
                    continue; // element i + 1 already used
                if (dp[mask] + nums[i] > target)
                    continue; // would overflow the open subset

                dp[mask | (1 << i)] = (dp[mask] + nums[i]) % target;
            }
        }

        return dp[full] == 0;
    }
};
