/**
 * @file combination_sum_iv.cpp
 * @brief LeetCode 377: Combination Sum IV.
 *
 * Problem: Combination Sum IV
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/combination-sum-iv/
 *
 * Given an array of distinct integers nums and a target integer target, return the number of possible combinations that add up to target.
 *
 * The test cases are generated so that the answer can fit in a 32-bit integer.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [1,2,3], target = 4
 * Output: 7
 * Explanation:
 * The possible combination ways are:
 * (1, 1, 1, 1)
 * (1, 1, 2)
 * (1, 2, 1)
 * (1, 3)
 * (2, 1, 1)
 * (2, 2)
 * (3, 1)
 * Note that different sequences are counted as different combinations.
 *
 * Example 2:
 *
 * Input: nums = [9], target = 3
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 200
 *
 * - 1 <= nums[i] <= 1000
 *
 * - All the elements of nums are unique.
 *
 * - 1 <= target <= 1000
 *
 *  
 *
 * Follow up: What if negative numbers are allowed in the given array? How does it change the problem? What limitation we need to add to the question to allow negative numbers?
 */

#include <string>
#include <vector>

/**
 * State:     dp[t] = number of sequences (order matters) of elements
 *            from nums that sum to t (t from 0 to target).
 * Recurrence: dp[t] = sum of dp[t - x] over every x in nums with
 *            x <= t: a sequence summing to t ends with some element
 *            x, and before it is any sequence summing to t - x.
 *            t is filled ASCENDING so dp[t - x] is already final,
 *            and elements may be reused without limit.
 *            The amount-outer, element-inner order is what makes
 *            these permutations: every position in the sequence
 *            chooses freely, so 1 + 2 and 2 + 1 are counted
 *            separately. (Coin outer, amount inner would count
 *            combinations instead - see coin_change_ii.cpp.)
 * Base case: dp[0] = 1 (one empty sequence sums to 0), rest 0.
 * Answer:    dp[target].
 *
 * Example: nums = [1, 2, 3], target = 4.
 *          dp = [1, 1, 2, 4, 7] for t = 0..4,
 *          so dp[4] = 7 -> answer 7.
 */
class Solution
{
public:
    int combinationSum4(std::vector<int>& nums, int target)
    {
        // unsigned on purpose: intermediate counts can pass INT_MAX
        // even though the final answer fits in a signed 32-bit int.
        // Only additions are involved, so wrap-around arithmetic
        // still lands on the exact answer.
        std::vector<unsigned int> dp(target + 1, 0);
        dp[0] = 1; // one empty sequence

        // Ascending: elements may be reused without limit.
        for (int t = 1; t <= target; ++t)
        {
            for (int x : nums)
            {
                if (x <= t)
                    dp[t] += dp[t - x];
            }
        }

        return static_cast<int>(dp[target]);
    }
};
