/**
 * @file jump_game_ii.cpp
 * @brief LeetCode 45: Jump Game II.
 *
 * Problem: Jump Game II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/jump-game-ii/
 *
 * You are given a 0-indexed array of integers nums of length n. You are initially positioned at index 0.
 *
 * Each element nums[i] represents the maximum length of a forward jump from index i. In other words, if you are at index i, you can jump to any index (i + j) where:
 *
 * - 0 <= j <= nums[i] and
 *
 * - i + j < n
 *
 * Return the minimum number of jumps to reach index n - 1. The test cases are generated such that you can reach index n - 1.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [2,3,1,1,4]
 * Output: 2
 * Explanation: The minimum number of jumps to reach the last index is 2. Jump 1 step from index 0 to 1, then 3 steps to the last index.
 *
 * Example 2:
 *
 * Input: nums = [2,3,0,1,4]
 * Output: 2
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 104
 *
 * - 0 <= nums[i] <= 1000
 *
 * - It's guaranteed that you can reach nums[n - 1].
 */

#include <string>
#include <vector>
#include <limits.h>

/**
 * At any i-th position, the min number of jumps is:
 *
 * dp[i] = min(dp[j] + 1) for every j in nums[0..i-1] that can reach i in 1 step.
 *
 * dp[0] = 0
 */
class Solution
{
public:
    int jump(std::vector<int> &nums)
    {
        size_t n = nums.size();
        std::vector<int> dp(n, INT_MAX);

        dp[0] = 0;
        for (int i = 1; i < (int) n; ++i)
        {
            for (int j = 0; j < i; ++j)
            {
                if (j + nums[j] >= i)
                {
                    dp[i] = std::min(dp[j] + 1, dp[i]);
                }
            }
        }
        return dp[n - 1];
    }

    /**
     * every position reachable within k jumps forms one contiguous range,
     * and jump k+1 extends that range to the furthest point reachable from
     * anywhere inside it. So you just sweep once, tracking the current range's
     * end and the furthest reach within it; each time you step past the range's end,
     * you've spent another jump. O(n) time, O(1) space.
     */
    int jumpOptimized(std::vector<int> &nums)
    {
        int jumps = 0;
        int curEnd = 0;   // end of the range reachable with `jumps` jumps
        int farthest = 0; // furthest index reachable with one more jump
        for (int i = 0; i < (int) nums.size() - 1; ++i)
        {
            farthest = std::max(farthest, i + nums[i]);
            if (i == curEnd)
            { // current range exhausted, must jump
                ++jumps;
                curEnd = farthest;
            }
        }
        return jumps;
    }
};
