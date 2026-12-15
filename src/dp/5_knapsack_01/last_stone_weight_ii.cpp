/**
 * @file last_stone_weight_ii.cpp
 * @brief LeetCode 1049: Last Stone Weight II.
 *
 * Problem: Last Stone Weight II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/last-stone-weight-ii/
 *
 * You are given an array of integers stones where stones[i] is the weight of the ith stone.
 *
 * We are playing a game with the stones. On each turn, we choose any two stones and smash them together. Suppose the stones have weights x and y with x <= y. The result of this smash is:
 *
 * - If x == y, both stones are destroyed, and
 *
 * - If x != y, the stone of weight x is destroyed, and the stone of weight y has new weight y - x.
 *
 * At the end of the game, there is at most one stone left.
 *
 * Return the smallest possible weight of the left stone. If there are no stones left, return 0.
 *
 *  
 *
 * Example 1:
 *
 * Input: stones = [2,7,4,1,8,1]
 * Output: 1
 * Explanation:
 * We can combine 2 and 4 to get 2, so the array converts to [2,7,1,8,1] then,
 * we can combine 7 and 8 to get 1, so the array converts to [2,1,1,1] then,
 * we can combine 2 and 1 to get 1, so the array converts to [1,1,1] then,
 * we can combine 1 and 1 to get 0, so the array converts to [1], then that's the optimal value.
 *
 * Example 2:
 *
 * Input: stones = [31,26,33,21,40]
 * Output: 5
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= stones.length <= 30
 *
 * - 1 <= stones[i] <= 100
 */

#include <string>
#include <vector>
#include <numeric>

/**
 * Smashing stones in some order ends with |P - N|, where P and N are
 * two groups the stones are split into (each smash is a subtraction,
 * so every stone ends up with a + or - sign). The smallest leftover
 * comes from the most even split: make one group's sum as close to
 * total / 2 as possible without passing it. That is 0/1 knapsack
 * reachability with capacity total / 2.
 *
 * State:     dp[s] = true if some subset of the stones seen so far
 *            sums to s (s from 0 to total / 2).
 * Recurrence: for each stone x (stones numbered 1..n), either skip x,
 *            keeping dp[s], or take x, giving dp[s - x].
 *            s runs DESCENDING from total / 2 to x so dp[s - x] still
 *            holds the previous stone's row and x is used once only.
 * Base case: dp[0] = true (the empty subset), rest false.
 * Answer:    total - 2 * best, where best is the largest reachable
 *            s <= total / 2 (the other group weighs total - best).
 *
 * Example: stones = [2, 7, 4, 1, 8, 1], total = 23, capacity 11.
 *          Every sum 0..11 is reachable (11 = 8 + 2 + 1), so
 *          best = 11 and the answer is 23 - 2 * 11 = 1.
 */
class Solution
{
public:
    int lastStoneWeightII(std::vector<int>& stones)
    {
        int total = std::accumulate(stones.begin(), stones.end(), 0);
        int capacity = total / 2;

        std::vector<bool> dp(capacity + 1, false);
        dp[0] = true; // empty subset

        for (int x : stones)
        {
            // Descending: each stone is used at most once.
            for (int s = capacity; s >= x; --s)
            {
                dp[s] = dp[s] || dp[s - x];
            }
        }

        int best = capacity;
        while (!dp[best])
            --best; // dp[0] is true, so this always stops

        return total - 2 * best;
    }
};
