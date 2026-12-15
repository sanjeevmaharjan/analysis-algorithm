/**
 * @file longest_increasing_subsequence.cpp
 * @brief LeetCode 300: Longest Increasing Subsequence.
 *
 * Problem: Longest Increasing Subsequence
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/longest-increasing-subsequence/
 *
 * Given an integer array nums, return the length of the longest strictly increasing subsequence.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [10,9,2,5,3,7,101,18]
 * Output: 4
 * Explanation: The longest increasing subsequence is [2,3,7,101], therefore the length is 4.
 *
 * Example 2:
 *
 * Input: nums = [0,1,0,3,2,3]
 * Output: 4
 *
 * Example 3:
 *
 * Input: nums = [7,7,7,7,7,7,7]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 2500
 *
 * - -104 <= nums[i] <= 104
 *
 *  
 *
 * Follow up: Can you come up with an algorithm that runs in O(n log(n)) time complexity?
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i] = length of the longest strictly increasing
 *            subsequence ending at position i (1-based, nums[1..n]),
 *            so nums[i] is its last element.
 * Recurrence: dp[i] = 1 + max(dp[j]) over all j < i with nums[j] < nums[i]
 *            - append nums[i] to the best subsequence it can extend;
 *            if no such j exists, dp[i] = 1 (nums[i] alone).
 * Base case: dp[i] = 1 for every i before extending.
 * Answer:    max(dp[1], ..., dp[n]) - the best subsequence can end anywhere.
 *
 * Example: nums = [10, 9, 2, 5, 3, 7, 101, 18]
 *          dp   = [ 1, 1, 1, 2, 2, 3,   4,  4]  ->  answer 4
 *          (subsequence 2, 3, 7, 101).
 */
class Solution
{
public:
    int lengthOfLIS(std::vector<int> &nums)
    {
        size_t n = nums.size();
        std::vector<int> dp(n, 1); // base case: each element alone
        int best = 1;

        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < i; ++j)
            {
                if (nums[j] < nums[i])
                    dp[i] = std::max(dp[i], dp[j] + 1);
            }
            best = std::max(best, dp[i]);
        }

        return best;
    }

    /**
     * O(n log n) patience sorting: tails[k] is the smallest possible
     * last element of an increasing subsequence of length k + 1 seen
     * so far. Each x replaces the first tail >= x (lower_bound), which
     * keeps every length's ending as small as possible and leaves the
     * most room to extend; if x beats every tail it extends the longest
     * length. tails stays sorted, so the search is binary, and its
     * final size is the LIS length (tails itself is not a subsequence).
     *
     * Example: nums = [10, 9, 2, 5, 3, 7, 101, 18]
     *          tails ends as [2, 3, 7, 18]  ->  answer 4.
     */
    int lengthOfLISFast(std::vector<int> &nums)
    {
        std::vector<int> tails;

        for (int x : nums)
        {
            auto it = std::lower_bound(tails.begin(), tails.end(), x);
            if (it == tails.end())
                tails.push_back(x);
            else
                *it = x;
        }

        return static_cast<int>(tails.size());
    }
};
