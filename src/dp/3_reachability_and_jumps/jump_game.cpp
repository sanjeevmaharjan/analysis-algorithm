/**
 * @file jump_game.cpp
 * @brief LeetCode 55: Jump Game.
 *
 * Problem: Jump Game
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/jump-game/
 *
 * You are given an integer array nums. You are initially positioned at the array's first index, and each element in the array represents your maximum jump length at that position.
 *
 * Return true if you can reach the last index, or false otherwise.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [2,3,1,1,4]
 * Output: true
 * Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
 *
 * Example 2:
 *
 * Input: nums = [3,2,1,0,4]
 * Output: false
 * Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which makes it impossible to reach the last index.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 104
 *
 * - 0 <= nums[i] <= 105
 */

#include <string>
#include <vector>

/**
 * At i-th position.
 *
 * dp[i] = Any previous step j is reachable and can reach i-th position from j.
 *
 * dp[i] = for any j in dp[0..i-1], dp[j] = true and j + nums[j] >= i
 *
 * Base case: dp[0] = true
 */
class Solution
{
public:
    bool canJump(std::vector<int> &nums)
    {
        size_t n = nums.size();

        std::vector<bool> dp(n);

        dp[0] = true;
        for (int i = 1; i < (int) n; ++i)
        {
            for (int j = 0; j < i; ++j)
            {
                if (dp[j] && j + nums[j] >= i) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n-1];
    }

    /**
     * the only thing that matters at each position is the furthest index reachable so far.
     * If you arrive at i and i is beyond that reach, you're stuck and nothing later can save you.
     * Otherwise you extend the reach to max(reach, i + nums[i]) and move on. One pass, O(n) time, O(1) space.
     */
    bool canJumpOptimized(std::vector<int> &nums)
    {
        int reach = 0;

        for (int i = 0; i < (int) nums.size(); ++i)
        {
            if (i > reach) return false;
            reach = std::max(reach, i + nums[i]);
        }

        return true;
    }
};
