/**
 * @file maximum_length_of_pair_chain.cpp
 * @brief LeetCode 646: Maximum Length of Pair Chain.
 *
 * Problem: Maximum Length of Pair Chain
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/maximum-length-of-pair-chain/
 *
 * You are given an array of n pairs pairs where pairs[i] = [lefti, righti] and lefti < righti.
 *
 * A pair p2 = [c, d] follows a pair p1 = [a, b] if b < c. A chain of pairs can be formed in this fashion.
 *
 * Return the length longest chain which can be formed.
 *
 * You do not need to use up all the given intervals. You can select pairs in any order.
 *
 *  
 *
 * Example 1:
 *
 * Input: pairs = [[1,2],[2,3],[3,4]]
 * Output: 2
 * Explanation: The longest chain is [1,2] -> [3,4].
 *
 * Example 2:
 *
 * Input: pairs = [[1,2],[7,8],[4,5]]
 * Output: 3
 * Explanation: The longest chain is [1,2] -> [4,5] -> [7,8].
 *
 *  
 *
 * Constraints:
 *
 * - n == pairs.length
 *
 * - 1 <= n <= 1000
 *
 * - -1000 <= lefti < righti <= 1000
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * Sort the pairs by right end ascending first. Pairs may be selected
 * in any order, so sorting loses nothing, and afterwards every chain
 * predecessor of pair i appears before it: if pair j precedes pair i
 * then right[j] < left[i] < right[i], so right[j] < right[i].
 *
 * State:     dp[i] = length of the longest chain ending with pair i
 *            (1-based, pairs sorted by right end), pair i included.
 * Recurrence: dp[i] = 1 + max(dp[j]) over all j < i with
 *            right[j] < left[i] - append pair i to the best chain it
 *            can follow; if no such j exists, dp[i] = 1 (pair i alone).
 * Base case: dp[i] = 1 for every i before extending.
 * Answer:    max(dp[1], ..., dp[n]) - the best chain can end anywhere.
 *
 * Example: pairs = [[1,2], [7,8], [4,5]], sorted by right end:
 *          pairs = [[1,2], [4,5], [7,8]]
 *          dp    = [  1,     2,     3  ]  ->  answer 3.
 */
class Solution
{
public:
    int findLongestChain(std::vector<std::vector<int>> &pairs)
    {
        std::sort(pairs.begin(), pairs.end(),
                  [](const std::vector<int> &a, const std::vector<int> &b)
                  { return a[1] < b[1]; });

        size_t n = pairs.size();
        std::vector<int> dp(n, 1); // base case: each pair alone
        int best = 1;

        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < i; ++j)
            {
                if (pairs[j][1] < pairs[i][0])
                    dp[i] = std::max(dp[i], dp[j] + 1);
            }
            best = std::max(best, dp[i]);
        }

        return best;
    }
};
