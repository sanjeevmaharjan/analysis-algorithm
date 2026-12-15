/**
 * @file number_of_longest_increasing_subsequence.cpp
 * @brief LeetCode 673: Number of Longest Increasing Subsequence.
 *
 * Problem: Number of Longest Increasing Subsequence
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/number-of-longest-increasing-subsequence/
 *
 * Given an integer array nums, return the number of longest increasing subsequences.
 *
 * Notice that the sequence has to be strictly increasing.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [1,3,5,4,7]
 * Output: 2
 * Explanation: The two longest increasing subsequences are [1, 3, 4, 7] and [1, 3, 5, 7].
 *
 * Example 2:
 *
 * Input: nums = [2,2,2,2,2]
 * Output: 5
 * Explanation: The length of the longest increasing subsequence is 1, and there are 5 increasing subsequences of length 1, so output 5.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 2000
 *
 * - -106 <= nums[i] <= 106
 *
 * - The answer is guaranteed to fit inside a 32-bit integer.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     len[i] = length of the longest strictly increasing
 *            subsequence ending at position i (1-based, nums[1..n]),
 *            cnt[i] = how many such subsequences achieve len[i].
 * Recurrence: for each j < i with nums[j] < nums[i], extending j gives
 *            a candidate of length len[j] + 1:
 *            - if len[j] + 1 > len[i]: len[i] = len[j] + 1 and
 *              cnt[i] = cnt[j] (a strictly longer ending replaces all
 *              previously counted ones);
 *            - if len[j] + 1 == len[i]: cnt[i] += cnt[j] (another
 *              predecessor reaching the same best length adds its ways).
 * Base case: len[i] = 1, cnt[i] = 1 (nums[i] alone) for every i.
 * Answer:    sum of cnt[i] over all i with len[i] equal to the overall
 *            maximum length - every longest subsequence ends somewhere.
 *
 * Example: nums = [1, 3, 5, 4, 7]
 *          len  = [1, 2, 3, 3, 4]
 *          cnt  = [1, 1, 1, 1, 2]  ->  answer 2
 *          (1,3,5,7 and 1,3,4,7; the 7 extends both length-3 endings).
 */
class Solution
{
public:
    int findNumberOfLIS(std::vector<int> &nums)
    {
        size_t n = nums.size();
        std::vector<int> len(n, 1); // base case: each element alone
        std::vector<int> cnt(n, 1);
        int best = 1;

        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < i; ++j)
            {
                if (nums[j] >= nums[i])
                    continue;
                if (len[j] + 1 > len[i])
                {
                    len[i] = len[j] + 1;
                    cnt[i] = cnt[j];
                }
                else if (len[j] + 1 == len[i])
                {
                    cnt[i] += cnt[j];
                }
            }
            best = std::max(best, len[i]);
        }

        int answer = 0;
        for (size_t i = 0; i < n; ++i)
        {
            if (len[i] == best)
                answer += cnt[i];
        }
        return answer;
    }
};
