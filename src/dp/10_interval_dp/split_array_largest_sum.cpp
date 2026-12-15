/**
 * @file split_array_largest_sum.cpp
 * @brief LeetCode 410: Split Array Largest Sum.
 *
 * Problem: Split Array Largest Sum
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/split-array-largest-sum/
 *
 * Given an integer array nums and an integer k, split nums into k non-empty subarrays such that the largest sum of any subarray is minimized.
 *
 * Return the minimized largest sum of the split.
 *
 * A subarray is a contiguous part of the array.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [7,2,5,10,8], k = 2
 * Output: 18
 * Explanation: There are four ways to split nums into two subarrays.
 * The best way is to split it into [7,2,5] and [10,8], where the largest sum among the two subarrays is only 18.
 *
 * Example 2:
 *
 * Input: nums = [1,2,3,4,5], k = 2
 * Output: 9
 * Explanation: There are four ways to split nums into two subarrays.
 * The best way is to split it into [1,2,3] and [4,5], where the largest sum among the two subarrays is only 9.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 1000
 *
 * - 0 <= nums[i] <= 106
 *
 * - 1 <= k <= min(50, nums.length)
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[p,i] = smallest possible largest subarray sum when the
 *            first i elements (1-based, nums[1..i]) are split into
 *            exactly p non-empty subarrays.
 * Recurrence: fill p from 1..k and i increasing; choose j < i as the end
 *            of the first p-1 subarrays, so the last subarray is
 *            nums[j+1..i] with sum prefix[i] - prefix[j]. The largest sum
 *            for this split is max(dp[p-1,j], prefix[i] - prefix[j]);
 *            take the minimum over j.
 * Base case: dp[1,i] = prefix[i] (one subarray takes everything);
 *            dp[p,i] is impossible when i < p.
 * Answer:    dp[k,n].
 *
 * Example: nums = [7,2,5,10,8], k = 2, prefix = [0,7,9,14,24,32]
 *          dp[1,i] = [7, 9, 14, 24, 32]
 *          dp[2,5] = min(max(7,25), max(9,23), max(14,18), max(24,8))
 *                  = min(25, 23, 18, 24) = 18  ->  answer 18
 *          (split [7,2,5] | [10,8])
 */
class Solution
{
public:
    int splitArray(std::vector<int>& nums, int k) {
        int n = nums.size();
        std::vector<long long> prefix(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            prefix[i] = prefix[i - 1] + nums[i - 1];

        const long long INF = (long long)4e18;
        std::vector<std::vector<long long>> dp(
            k + 1, std::vector<long long>(n + 1, INF));
        for (int i = 1; i <= n; ++i)
            dp[1][i] = prefix[i];

        for (int p = 2; p <= k; ++p)
        {
            for (int i = p; i <= n; ++i) // need at least p elements
            {
                for (int j = p - 1; j < i; ++j) // last subarray is j+1..i
                {
                    long long largest = std::max(dp[p - 1][j],
                                                 prefix[i] - prefix[j]);
                    dp[p][i] = std::min(dp[p][i], largest);
                }
            }
        }
        return (int)dp[k][n];
    }
};
