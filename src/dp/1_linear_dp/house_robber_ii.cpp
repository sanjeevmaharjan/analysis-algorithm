/**
 * @file house_robber_ii.cpp
 * @brief LeetCode 213: House Robber II.
 *
 * Problem: House Robber II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/house-robber-ii/
 *
 * You are a professional robber planning to rob houses along a street. Each house has a certain amount of money stashed. All houses at this place are arranged in a circle. That means the first house is the neighbor of the last one. Meanwhile, adjacent houses have a security system connected, and it will automatically contact the police if two adjacent houses were broken into on the same night.
 *
 * Given an integer array nums representing the amount of money of each house, return the maximum amount of money you can rob tonight without alerting the police.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [2,3,2]
 * Output: 3
 * Explanation: You cannot rob house 1 (money = 2) and then rob house 3 (money = 2), because they are adjacent houses.
 *
 * Example 2:
 *
 * Input: nums = [1,2,3,1]
 * Output: 4
 * Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
 * Total amount you can rob = 1 + 3 = 4.
 *
 * Example 3:
 *
 * Input: nums = [1,2,3]
 * Output: 3
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 100
 *
 * - 0 <= nums[i] <= 1000
 */

#include <string>
#include <vector>

/**
 * Same as house robber, but since it is cyclic, 0 and n-1 cannot be robbed at once.
 * So, either rob n-1 and skip 0 and vice versa.
 * For that, rob 0..n-2 and 1..n-1 and choose whichever's the max.
 */
class Solution
{
public:
    int rob(std::vector<int> &nums)
    {
        size_t n = nums.size();

        if (n == 1)
            return nums[0];
        if (n == 2)
            return std::max(nums[0], nums[1]);

        auto robbing = [&nums](int from, int size)
        {
            // Initial case is dp[2] = max(dp[0] + nums[2], dp[1])
            int minus2 = nums[from];                       // Initialized to dp[0]
            int minus1 = std::max(minus2, nums[from + 1]); // Initialized to dp[1]

            if (size == 2) // Since, loop starts at (from + 2), at n=3, sizes are 2 and the loop wouldn't run at all
                return minus1;

            int ith;
            for (int i = from + 2; i < (from + size); ++i, minus2 = minus1, minus1 = ith)
            {
                ith = std::max(minus2 + nums[i], minus1);
            }

            return ith;
        };

        return std::max(robbing(0, n - 1), robbing(1, n - 1));
    }
};
