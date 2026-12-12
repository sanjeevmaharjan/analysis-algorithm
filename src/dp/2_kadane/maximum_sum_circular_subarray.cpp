/**
 * @file maximum_sum_circular_subarray.cpp
 * @brief LeetCode 918: Maximum Sum Circular Subarray.
 *
 * Problem: Maximum Sum Circular Subarray
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/maximum-sum-circular-subarray/
 *
 * Given a circular integer array nums of length n, return the maximum possible sum of a non-empty subarray of nums.
 *
 * A circular array means the end of the array connects to the beginning of the array. Formally, the next element of nums[i] is nums[(i + 1) % n] and the previous element of nums[i] is nums[(i - 1 + n) % n].
 *
 * A subarray may only include each element of the fixed buffer nums at most once. Formally, for a subarray nums[i], nums[i + 1], ..., nums[j], there does not exist i <= k1, k2 <= j with k1 % n == k2 % n.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [1,-2,3,-2]
 * Output: 3
 * Explanation: Subarray [3] has maximum sum 3.
 *
 * Example 2:
 *
 * Input: nums = [5,-3,5]
 * Output: 10
 * Explanation: Subarray [5,5] has maximum sum 5 + 5 = 10.
 *
 * Example 3:
 *
 * Input: nums = [-3,-2,-3]
 * Output: -2
 * Explanation: Subarray [-2] has maximum sum -2.
 *
 *  
 *
 * Constraints:
 *
 * - n == nums.length
 *
 * - 1 <= n <= 3 * 104
 *
 * - -3 * 104 <= nums[i] <= 3 * 104
 */

#include <string>
#include <vector>
#include <limits.h>

/**
 * Maximum sum circular subarray.
 *
 * State:     maxDp[i] = largest sum of a subarray ending at position i,
 *            minDp[i] = smallest sum of a subarray ending at position i
 *            (1-based, nums[1..n]).
 * Recurrence: maxDp[i] = max(nums[i], maxDp[i-1] + nums[i])
 *             minDp[i] = min(nums[i], minDp[i-1] + nums[i])
 *            - start fresh at i, or extend the best/worst subarray ending
 *              at i-1.
 * Base case: maxDp[1] = minDp[1] = nums[1].
 * Answer:    the best circular subarray either does not wrap, or it does.
 *            No wrap: plain Kadane's, maxSum = max(maxDp[1..n]).
 *            Wrap: the subarray is the whole array minus a contiguous
 *            middle chunk, so maximise it by minimising the chunk removed:
 *            total - minSum, where total is the sum of the whole array
 *            and minSum = min(minDp[1..n]).
 *            Answer = max(maxSum, total - minSum), with one exception:
 *            if every element is negative, minSum = total, so
 *            total - minSum = 0 - the empty subarray, which is not allowed.
 *            That case is exactly maxSum < 0, so return maxSum.
 *
 */
class Solution
{
public:
    int maxSubarraySumCircular(std::vector<int> &nums)
    {
        int curMax = nums[0], curMin = nums[0];
        int maxSum = nums[0], minSum = nums[0], total = nums[0];
        for (int i = 1; i < (int)nums.size(); ++i)
        {
            int x = nums[i];
            curMax = std::max(x, curMax + x);
            curMin = std::min(x, curMin + x);
            maxSum = std::max(maxSum, curMax);
            minSum = std::min(minSum, curMin);
            total += x;
        }
        if (maxSum < 0)
            return maxSum; // all negative: wrap case would be empty
        return std::max(maxSum, total - minSum);
    }

    /**
     * Optimization: Why it works: a negative running sum can never help a future maximum,
     * so it's discarded instead of compared against — that deletes the max(x, curMax + x) call.
     * Symmetrically, a positive running sum can never help a future minimum,
     * so if (curMin > 0) curMin = 0 deletes the min(x, curMin + x) call.
     * Per iteration that takes you from 4 max/min calls down to 2, plus 2 cheap resets.
     */
    int maxSubarraySumCircularOptimized(std::vector<int> &nums)
    {
        int curMax = 0, curMin = 0;
        int maxSum = INT_MIN, minSum = INT_MAX, total = 0;
        for (int x : nums)
        {
            curMax += x;
            maxSum = std::max(maxSum, curMax);
            if (curMax < 0)
                curMax = 0;

            curMin += x;
            minSum = std::min(minSum, curMin);
            if (curMin > 0)
                curMin = 0;

            total += x;
        }
        if (maxSum < 0)
            return maxSum;
        return std::max(maxSum, total - minSum);
    }
};
