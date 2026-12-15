/**
 * @file minimum_cost_to_cut_a_stick.cpp
 * @brief LeetCode 1547: Minimum Cost to Cut a Stick.
 *
 * Problem: Minimum Cost to Cut a Stick
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/minimum-cost-to-cut-a-stick/
 *
 * Given a wooden stick of length n units. The stick is labelled from 0 to n. For example, a stick of length 6 is labelled as follows:
 *
 * Given an integer array cuts where cuts[i] denotes a position you should perform a cut at.
 *
 * You should perform the cuts in order, you can change the order of the cuts as you wish.
 *
 * The cost of one cut is the length of the stick to be cut, the total cost is the sum of costs of all cuts. When you cut a stick, it will be split into two smaller sticks (i.e. the sum of their lengths is the length of the stick before the cut). Please refer to the first example for a better explanation.
 *
 * Return the minimum total cost of the cuts.
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 7, cuts = [1,3,4,5]
 * Output: 16
 * Explanation: Using cuts order = [1, 3, 4, 5] as in the input leads to the following scenario:
 *
 * The first cut is done to a rod of length 7 so the cost is 7. The second cut is done to a rod of length 6 (i.e. the second part of the first cut), the third is done to a rod of length 4 and the last cut is to a rod of length 3. The total cost is 7 + 6 + 4 + 3 = 20.
 * Rearranging the cuts to be [3, 5, 1, 4] for example will lead to a scenario with total cost = 16 (as shown in the example photo 7 + 4 + 3 + 2 = 16).
 *
 * Example 2:
 *
 * Input: n = 9, cuts = [5,6,1,4,2]
 * Output: 22
 * Explanation: If you try the given cuts ordering the cost will be 25.
 * There are many orderings with total cost <= 25, for example, the order [4, 6, 5, 2, 1] has total cost = 22 which is the minimum possible.
 *
 *  
 *
 * Constraints:
 *
 * - 2 <= n <= 106
 *
 * - 1 <= cuts.length <= min(n - 1, 100)
 *
 * - 1 <= cuts[i] <= n - 1
 *
 * - All the integers in cuts array are distinct.
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     dp[i,j] = minimum cost to make every cut strictly between
 *            points i and j (1-based over the sorted list
 *            points = [0, ...cuts, n]), where points i and j are the
 *            current ends of the stick piece.
 * Recurrence: fill by increasing interval length; choose k strictly
 *            between i and j as the FIRST cut made in this piece. It costs
 *            the whole piece length points[j] - points[i], then the two
 *            smaller pieces are independent: dp[i,k] + dp[k,j].
 *            Take the minimum over k.
 * Base case: dp[i,j] = 0 when j = i + 1 (no cut left inside the piece).
 * Answer:    dp[1,m], where m = cuts.size() + 2 points in total.
 *
 * Example: n = 7, cuts = [1,3,4,5], points = [0,1,3,4,5,7]
 *          one cut inside: dp[1,3]=3, dp[2,4]=3, dp[3,5]=2, dp[4,6]=3
 *          dp[1,4]=7, dp[2,5]=6, dp[3,6]=6
 *          dp[1,5]=10, dp[2,6]=12
 *          dp[1,6] = 7 + min(12, 3+6, 7+3, 10) = 16  ->  answer 16
 */
class Solution
{
public:
    int minCost(int n, std::vector<int>& cuts) {
        std::sort(cuts.begin(), cuts.end());
        int m = cuts.size() + 2;
        // points[1..m]: the two stick ends plus every cut position.
        std::vector<int> points(m + 1, 0);
        for (int i = 2; i < m; ++i)
            points[i] = cuts[i - 2];
        points[m] = n;

        std::vector<std::vector<int>> dp(m + 2, std::vector<int>(m + 2, 0));
        for (int len = 3; len <= m; ++len)
        {
            for (int i = 1; i + len - 1 <= m; ++i)
            {
                int j = i + len - 1;
                dp[i][j] = INT_MAX;
                for (int k = i + 1; k < j; ++k) // first cut at points[k]
                {
                    int cost = (points[j] - points[i]) + dp[i][k] + dp[k][j];
                    dp[i][j] = std::min(dp[i][j], cost);
                }
            }
        }
        return dp[1][m];
    }
};
