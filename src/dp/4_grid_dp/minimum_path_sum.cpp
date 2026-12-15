/**
 * @file minimum_path_sum.cpp
 * @brief LeetCode 64: Minimum Path Sum.
 *
 * Problem: Minimum Path Sum
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/minimum-path-sum/
 *
 * Given a m x n grid filled with non-negative numbers, find a path from top left to bottom right, which minimizes the sum of all numbers along its path.
 *
 * Note: You can only move either down or right at any point in time.
 *
 *  
 *
 * Example 1:
 *
 * Input: grid = [[1,3,1],[1,5,1],[4,2,1]]
 * Output: 7
 * Explanation: Because the path 1 → 3 → 1 → 1 → 1 minimizes the sum.
 *
 * Example 2:
 *
 * Input: grid = [[1,2,3],[4,5,6]]
 * Output: 12
 *
 *  
 *
 * Constraints:
 *
 * - m == grid.length
 *
 * - n == grid[i].length
 *
 * - 1 <= m, n <= 200
 *
 * - 0 <= grid[i][j] <= 200
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum sum of a path from the top-left corner
 *            to cell (i,j), including both ends (1-based, i = 1..m
 *            rows, j = 1..n columns).
 * Recurrence: dp[i,j] = grid[i,j] + min(dp[i-1,j], dp[i,j-1])
 *            - the last step comes from the top cell or the left
 *            cell, whichever path was cheaper. On the first row only
 *            the left neighbour exists, on the first column only
 *            the top neighbour.
 * Base case: dp[1,1] = grid[1,1].
 * Answer:    dp[m,n] - cheapest path to the bottom-right corner.
 *
 * Example: grid = [[1,3,1],[1,5,1],[4,2,1]]
 *          dp = [[1,4,5],
 *                [2,7,6],
 *                [6,8,7]]  ->  answer 7
 */
class Solution
{
public:
    int minPathSum(std::vector<std::vector<int>> &grid)
    {
        int m = grid.size();
        int n = grid[0].size();

        std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));

        // base case
        dp[0][0] = grid[0][0];

        // first row: only reachable from the left
        for (int j = 1; j < n; ++j)
        {
            dp[0][j] = dp[0][j - 1] + grid[0][j];
        }

        // first column: only reachable from the top
        for (int i = 1; i < m; ++i)
        {
            dp[i][0] = dp[i - 1][0] + grid[i][0];
        }

        for (int i = 1; i < m; ++i)
        {
            for (int j = 1; j < n; ++j)
            {
                dp[i][j] = grid[i][j] + std::min(dp[i - 1][j], dp[i][j - 1]);
            }
        }

        return dp[m - 1][n - 1];
    }

    /**
     * One row only: dp[j] holds the current row's value for column j.
     * Before it is updated it still holds the row above (from top),
     * and dp[j-1] has already been updated to the current row
     * (from left), so min(dp[j], dp[j-1]) is the same recurrence.
     */
    int minPathSumOptimization(std::vector<std::vector<int>> &grid)
    {
        int m = grid.size();
        int n = grid[0].size();

        std::vector<int> dp(n, 0);

        // first row
        dp[0] = grid[0][0];
        for (int j = 1; j < n; ++j)
        {
            dp[j] = dp[j - 1] + grid[0][j];
        }

        for (int i = 1; i < m; ++i)
        {
            dp[0] += grid[i][0]; // first column: only from the top
            for (int j = 1; j < n; ++j)
            {
                dp[j] = grid[i][j] + std::min(dp[j], dp[j - 1]);
            }
        }

        return dp[n - 1];
    }
};
