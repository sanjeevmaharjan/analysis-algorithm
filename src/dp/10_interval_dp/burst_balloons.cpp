/**
 * @file burst_balloons.cpp
 * @brief LeetCode 312: Burst Balloons.
 *
 * Problem: Burst Balloons
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/burst-balloons/
 *
 * You are given n balloons, indexed from 0 to n - 1. Each balloon is painted with a number on it represented by an array nums. You are asked to burst all the balloons.
 *
 * If you burst the ith balloon, you will get nums[i - 1] * nums[i] * nums[i + 1] coins. If i - 1 or i + 1 goes out of bounds of the array, then treat it as if there is a balloon with a 1 painted on it.
 *
 * Return the maximum coins you can collect by bursting the balloons wisely.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [3,1,5,8]
 * Output: 167
 * Explanation:
 * nums = [3,1,5,8] --> [3,5,8] --> [3,8] --> [8] --> []
 * coins = 3*1*5 + 3*5*8 + 1*3*8 + 1*8*1 = 167
 *
 * Example 2:
 *
 * Input: nums = [1,5]
 * Output: 10
 *
 *  
 *
 * Constraints:
 *
 * - n == nums.length
 *
 * - 1 <= n <= 300
 *
 * - 0 <= nums[i] <= 100
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = maximum coins from bursting balloons i..j (1-based,
 *            after padding nums with a 1 at both ends), assuming the
 *            balloons just outside the interval are still present.
 * Recurrence: fill by increasing interval length; choose k in [i,j] as the
 *            LAST balloon burst in the interval. By then its neighbours
 *            are the fixed outside balloons, so it earns
 *            a[i-1] * a[k] * a[j+1], plus dp[i,k-1] + dp[k+1,j] for the
 *            two independent sides. Take the maximum over k.
 * Base case: empty interval = 0; dp[i,i] = a[i-1] * a[i] * a[i+1].
 * Answer:    dp[1,n] over all real balloons.
 *
 * Example: nums = [3,1,5,8], padded a = [1,3,1,5,8,1]
 *          dp[1,1]=3, dp[2,2]=15, dp[3,3]=40, dp[4,4]=40
 *          dp[1,2]=30, dp[2,3]=135, dp[3,4]=48
 *          dp[1,3]=159, dp[2,4]=159, dp[1,4]=167  ->  answer 167
 */
class Solution
{
public:
    int maxCoins(std::vector<int>& nums) {
        int n = nums.size();
        // a[1..n] are the balloons; a[0] and a[n+1] are the boundary 1s.
        std::vector<int> a(n + 2, 1);
        for (int i = 1; i <= n; ++i)
            a[i] = nums[i - 1];

        std::vector<std::vector<int>> dp(n + 2, std::vector<int>(n + 2, 0));
        for (int len = 1; len <= n; ++len)
        {
            for (int i = 1; i + len - 1 <= n; ++i)
            {
                int j = i + len - 1;
                for (int k = i; k <= j; ++k) // k bursts last
                {
                    int coins = a[i - 1] * a[k] * a[j + 1]
                              + dp[i][k - 1] + dp[k + 1][j];
                    dp[i][j] = std::max(dp[i][j], coins);
                }
            }
        }
        return dp[1][n];
    }
};
