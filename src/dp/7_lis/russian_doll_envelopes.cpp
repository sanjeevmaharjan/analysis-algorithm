/**
 * @file russian_doll_envelopes.cpp
 * @brief LeetCode 354: Russian Doll Envelopes.
 *
 * Problem: Russian Doll Envelopes
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/russian-doll-envelopes/
 *
 * You are given a 2D array of integers envelopes where envelopes[i] = [wi, hi] represents the width and the height of an envelope.
 *
 * One envelope can fit into another if and only if both the width and height of one envelope are greater than the other envelope's width and height.
 *
 * Return the maximum number of envelopes you can Russian doll (i.e., put one inside the other).
 *
 * Note: You cannot rotate an envelope.
 *
 *  
 *
 * Example 1:
 *
 * Input: envelopes = [[5,4],[6,4],[6,7],[2,3]]
 * Output: 3
 * Explanation: The maximum number of envelopes you can Russian doll is 3 ([2,3] => [5,4] => [6,7]).
 *
 * Example 2:
 *
 * Input: envelopes = [[1,1],[1,1],[1,1]]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= envelopes.length <= 105
 *
 * - envelopes[i].length == 2
 *
 * - 1 <= wi, hi <= 105
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * Sort by width ascending, and for equal widths height descending.
 * After sorting, widths along any subsequence are non-decreasing, so
 * nesting reduces to a strictly increasing subsequence of heights.
 * The descending tie-break is what makes that reduction valid: equal
 * widths then appear with non-increasing heights, so a strictly
 * increasing height subsequence can take at most one envelope of each
 * width - same-width envelopes can never nest, as required.
 *
 * State:     dp[i] = length of the longest strictly increasing
 *            subsequence of heights ending at envelope i (1-based,
 *            after sorting), i.e. the most envelopes that can nest
 *            ending with envelope i outermost.
 * Recurrence: dp[i] = 1 + max(dp[j]) over all j < i with
 *            height[j] < height[i]; if no such j exists, dp[i] = 1.
 *            With n up to 10^5 the O(n^2) scan is too slow, so the code
 *            evaluates this LIS by patience sorting instead: tails[k]
 *            is the smallest possible last height of an increasing
 *            subsequence of length k + 1, each height replaces the
 *            first tail >= it (lower_bound), and the final size of
 *            tails equals max(dp[1], ..., dp[n]).
 * Base case: dp[i] = 1 for every i; tails starts empty.
 * Answer:    max(dp[1], ..., dp[n]), computed as tails.size().
 *
 * Example: envelopes = [[5,4], [6,4], [6,7], [2,3]], sorted:
 *          envelopes = [[2,3], [5,4], [6,7], [6,4]]
 *          heights   = [  3,     4,     7,     4  ]
 *          dp        = [  1,     2,     3,     2  ]  ->  answer 3
 *          ([2,3] => [5,4] => [6,7]; note [6,4] cannot follow [6,7]
 *          or [5,4] in a valid nesting).
 */
class Solution
{
public:
    int maxEnvelopes(std::vector<std::vector<int>> &envelopes)
    {
        std::sort(envelopes.begin(), envelopes.end(),
                  [](const std::vector<int> &a, const std::vector<int> &b)
                  {
                      if (a[0] != b[0])
                          return a[0] < b[0]; // width ascending
                      return a[1] > b[1];     // height descending
                  });

        // Patience sorting on heights: LIS length in O(n log n).
        std::vector<int> tails;
        for (const auto &envelope : envelopes)
        {
            int height = envelope[1];
            auto it = std::lower_bound(tails.begin(), tails.end(), height);
            if (it == tails.end())
                tails.push_back(height);
            else
                *it = height;
        }

        return static_cast<int>(tails.size());
    }
};
