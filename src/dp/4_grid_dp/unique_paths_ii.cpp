/**
 * @file unique_paths_ii.cpp
 * @brief LeetCode 63: Unique Paths II.
 *
 * Problem: Unique Paths II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/unique-paths-ii/
 *
 * You are given an m x n integer array grid. There is a robot initially located at the top-left corner (i.e., grid[0][0]). The robot tries to move to the bottom-right corner (i.e., grid[m - 1][n - 1]). The robot can only move either down or right at any point in time.
 *
 * An obstacle and space are marked as 1 or 0 respectively in grid. A path that the robot takes cannot include any square that is an obstacle.
 *
 * Return the number of possible unique paths that the robot can take to reach the bottom-right corner.
 *
 * The testcases are generated so that the answer will be less than or equal to 2 * 109.
 *
 *  
 *
 * Example 1:
 *
 * Input: obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]
 * Output: 2
 * Explanation: There is one obstacle in the middle of the 3x3 grid above.
 * There are two ways to reach the bottom-right corner:
 * 1. Right -> Right -> Down -> Down
 * 2. Down -> Down -> Right -> Right
 *
 * Example 2:
 *
 * Input: obstacleGrid = [[0,1],[0,0]]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - m == obstacleGrid.length
 *
 * - n == obstacleGrid[i].length
 *
 * - 1 <= m, n <= 100
 *
 * - obstacleGrid[i][j] is 0 or 1.
 */

#include <string>
#include <vector>

/**
 * State:     dp[i,j] = number of unique paths from the top-left corner
 *            to cell (i,j) (1-based, i = 1..m rows, j = 1..n columns).
 * Recurrence: dp[i,j] = 0 if cell (i,j) is an obstacle - no path may
 *            enter it; otherwise dp[i,j] = dp[i-1,j] + dp[i,j-1]
 *            - arrive from the top cell with one down move, or from
 *            the left cell with one right move (a missing neighbour
 *            on the first row/column counts as 0).
 * Base case: dp[1,1] = 1 if the start cell is free, 0 if it is an
 *            obstacle.
 * Answer:    dp[m,n] - paths to the bottom-right corner.
 *
 * Example: obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]
 *          dp = [[1,1,1],
 *                [1,0,1],
 *                [1,1,2]]  ->  answer 2
 */
class Solution
{
public:
    int uniquePathsWithObstacles(std::vector<std::vector<int>> &obstacleGrid)
    {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();

        // long long: only the final answer is guaranteed to fit in int;
        // intermediate counts can be larger when obstacles block paths
        // further down.
        std::vector<std::vector<long long>> dp(m, std::vector<long long>(n, 0));

        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (obstacleGrid[i][j] == 1)
                {
                    dp[i][j] = 0; // obstacle: no path enters
                }
                else if (i == 0 && j == 0)
                {
                    dp[i][j] = 1; // base case: start cell
                }
                else
                {
                    long long fromTop = (i > 0) ? dp[i - 1][j] : 0;
                    long long fromLeft = (j > 0) ? dp[i][j - 1] : 0;
                    dp[i][j] = fromTop + fromLeft;
                }
            }
        }

        return (int)dp[m - 1][n - 1];
    }

    /**
     * One row only: dp[j] holds the current row's count for column j.
     * Before it is updated it still holds the row above (from top),
     * and dp[j-1] has already been updated to the current row
     * (from left), so dp[j] += dp[j-1] is the same recurrence.
     * An obstacle resets dp[j] to 0, which also blocks everything
     * to its right in this row until a path comes down from above.
     */
    int uniquePathsWithObstaclesOptimization(std::vector<std::vector<int>> &obstacleGrid)
    {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();

        std::vector<long long> dp(n, 0);
        dp[0] = (obstacleGrid[0][0] == 0) ? 1 : 0; // base case

        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (obstacleGrid[i][j] == 1)
                {
                    dp[j] = 0;
                }
                else if (j > 0)
                {
                    dp[j] += dp[j - 1];
                }
                // j == 0: dp[0] already holds the count from above
            }
        }

        return (int)dp[n - 1];
    }
};
