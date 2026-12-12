/**
 * @file maximum_subarray.cpp
 * @brief LeetCode 53: Maximum Subarray.
 *
 * Problem: Maximum Subarray
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/maximum-subarray/
 *
 * Given an integer array nums, find the subarray with the largest sum, and return its sum.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [-2,1,-3,4,-1,2,1,-5,4]
 * Output: 6
 * Explanation: The subarray [4,-1,2,1] has the largest sum 6.
 *
 * Example 2:
 *
 * Input: nums = [1]
 * Output: 1
 * Explanation: The subarray [1] has the largest sum 1.
 *
 * Example 3:
 *
 * Input: nums = [5,4,-1,7,8]
 * Output: 23
 * Explanation: The subarray [5,4,-1,7,8] has the largest sum 23.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 105
 *
 * - -104 <= nums[i] <= 104
 *
 *  
 *
 * Follow up: If you have figured out the O(n) solution, try coding another solution using the divide and conquer approach, which is more subtle.
 */

#include <string>
#include <vector>
#include <limits.h>

/**
 * State:     dp[i] = maximum sum of a subarray ending at position i
 *            (1-based, nums[1..n]).
 * Recurrence: dp[i] = max(nums[i], dp[i-1] + nums[i])
 *            - start fresh at i, or extend the best subarray ending at i-1.
 * Base case: dp[1] = nums[1].
 * Answer:    max(dp[1], ..., dp[n]) - the best subarray can end anywhere.
 *
 * Example: nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
 *          dp  = [-2, 1, -2, 4, 3, 5, 6, 1, 5]  ->  answer 6
 *          (subarray 4, -1, 2, 1).
 */
class Solution
{
public:
    int maxSubArray(std::vector<int> &nums)
    {
        size_t n = nums.size();

        int best = nums[0]; // if only one element
        // Initial case: dp[1] = max(nums[1], dp[0] + nums[1])
        for (int i = 1, ith = nums[0]; i < n; ++i)
        {
            ith = std::max(nums[i], ith + nums[i]);
            best = std::max(ith, best);
        }

        return best;
    }

    /**
     * One max only: if dp[i-1] < 0, extending it always loses to starting
     * fresh, so carrying max(0, dp[i-1]) instead of dp[i-1] changes nothing.
     * The reset `if (cur < 0) cur = 0` does that clamping, deleting the
     * restart max and leaving only the answer update. Update ans BEFORE
     * the reset, or an all-negative array returns 0 instead of its largest
     * (least negative) element.
     */
    int maxSubArrayOptimization(std::vector<int> &nums)
    {
        int cur = 0;
        int ans = INT_MIN;
        for (int x : nums)
        {
            cur += x;
            ans = std::max(ans, cur); // the only max
            if (cur < 0)
                cur = 0;
        }
        return ans;
    }
};
