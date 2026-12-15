/**
 * @file minimum_falling_path_sum.cpp
 * @brief LeetCode 931: Minimum Falling Path Sum.
 *
 * Problem: Minimum Falling Path Sum
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/minimum-falling-path-sum/
 *
 * Given an n x n array of integers matrix, return the minimum sum of any falling path through matrix.
 *
 * A falling path starts at any element in the first row and chooses the element in the next row that is either directly below or diagonally left/right. Specifically, the next element from position (row, col) will be (row + 1, col - 1), (row + 1, col), or (row + 1, col + 1).
 *
 *  
 *
 * Example 1:
 *
 * Input: matrix = [[2,1,3],[6,5,4],[7,8,9]]
 * Output: 13
 * Explanation: There are two falling paths with a minimum sum as shown.
 *
 * Example 2:
 *
 * Input: matrix = [[-19,57],[-40,-5]]
 * Output: -59
 * Explanation: The falling path with a minimum sum is shown.
 *
 *  
 *
 * Constraints:
 *
 * - n == matrix.length == matrix[i].length
 *
 * - 1 <= n <= 100
 *
 * - -100 <= matrix[i][j] <= 100
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum sum of a falling path that starts
 *            anywhere in the first row and ends at cell (i,j),
 *            including both ends (1-based, i,j = 1..n).
 * Recurrence: dp[i,j] = matrix[i,j] + min(dp[i-1,j-1], dp[i-1,j],
 *            dp[i-1,j+1]) - the previous cell is diagonally left,
 *            directly above, or diagonally right; terms that fall
 *            outside the matrix are skipped.
 * Base case: dp[1,j] = matrix[1,j] - a path can start at any cell
 *            of the first row.
 * Answer:    min(dp[n,1], ..., dp[n,n]) - the path can end anywhere
 *            in the last row.
 *
 * Example: matrix = [[2,1,3],[6,5,4],[7,8,9]]
 *          dp = [[2,1,3],
 *                [7,6,5],
 *                [13,13,14]]  ->  answer 13
 */
class Solution
{
public:
    int minFallingPathSum(std::vector<std::vector<int>> &matrix)
    {
        int n = matrix.size();

        std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));

        // base case: first row
        for (int j = 0; j < n; ++j)
        {
            dp[0][j] = matrix[0][j];
        }

        for (int i = 1; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                int best = dp[i - 1][j]; // directly above
                if (j > 0)
                {
                    best = std::min(best, dp[i - 1][j - 1]); // diagonally left
                }
                if (j < n - 1)
                {
                    best = std::min(best, dp[i - 1][j + 1]); // diagonally right
                }
                dp[i][j] = matrix[i][j] + best;
            }
        }

        int answer = dp[n - 1][0];
        for (int j = 1; j < n; ++j)
        {
            answer = std::min(answer, dp[n - 1][j]);
        }
        return answer;
    }

    /**
     * Two rows only: row i reads nothing but row i-1, so keep the
     * previous row in prev and build the current row in cur, then
     * swap. (One row in place does not work left to right, because
     * dp[j-1] would already hold the current row when column j
     * still needs the previous row's diagonal.)
     */
    int minFallingPathSumOptimization(std::vector<std::vector<int>> &matrix)
    {
        int n = matrix.size();

        std::vector<int> prev = matrix[0]; // base case: first row
        std::vector<int> cur(n, 0);

        for (int i = 1; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                int best = prev[j]; // directly above
                if (j > 0)
                {
                    best = std::min(best, prev[j - 1]); // diagonally left
                }
                if (j < n - 1)
                {
                    best = std::min(best, prev[j + 1]); // diagonally right
                }
                cur[j] = matrix[i][j] + best;
            }
            std::swap(prev, cur);
        }

        int answer = prev[0];
        for (int j = 1; j < n; ++j)
        {
            answer = std::min(answer, prev[j]);
        }
        return answer;
    }
};
