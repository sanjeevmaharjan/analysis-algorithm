/**
 * @file maximal_square.cpp
 * @brief LeetCode 221: Maximal Square.
 *
 * Problem: Maximal Square
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/maximal-square/
 *
 * Given an m x n binary matrix filled with 0's and 1's, find the largest square containing only 1's and return its area.
 *
 *  
 *
 * Example 1:
 *
 * Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
 * Output: 4
 *
 * Example 2:
 *
 * Input: matrix = [["0","1"],["1","0"]]
 * Output: 1
 *
 * Example 3:
 *
 * Input: matrix = [["0"]]
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - m == matrix.length
 *
 * - n == matrix[i].length
 *
 * - 1 <= m, n <= 300
 *
 * - matrix[i][j] is '0' or '1'.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = side length of the largest all-'1' square whose
 *            bottom-right corner is cell (i, j) (1-based).
 * Recurrence: if matrix[i,j] == '0', dp[i,j] = 0 - no square ends here.
 *            If matrix[i,j] == '1':
 *            dp[i,j] = 1 + min(dp[i-1,j], dp[i,j-1], dp[i-1,j-1])
 *            - a square ending here extends the squares ending above,
 *            left, and diagonally; the smallest of the three is the
 *            bottleneck, because all three must be all-'1' for the
 *            bigger square to be all-'1'.
 * Base case: first row and column: dp[i,j] = 1 if the cell is '1',
 *            else 0 (only 1x1 squares fit against the border).
 * Answer:    (max dp[i,j] over all cells)^2 - side squared is the area.
 *
 * Example: matrix = 1 0 1 0 0        dp = 1 0 1 0 0
 *                   1 0 1 1 1             1 0 1 1 1
 *                   1 1 1 1 1             1 1 1 2 2
 *                   1 0 0 1 0             1 0 0 1 0
 *          max side = 2  ->  answer 4.
 */
class Solution
{
public:
    int maximalSquare(std::vector<std::vector<char>> &matrix)
    {
        size_t rows = matrix.size();
        size_t cols = matrix[0].size();
        std::vector<std::vector<int>> dp(rows, std::vector<int>(cols, 0));
        int bestSide = 0;

        for (size_t i = 0; i < rows; ++i)
        {
            for (size_t j = 0; j < cols; ++j)
            {
                if (matrix[i][j] != '1')
                    continue; // dp[i,j] stays 0
                if (i == 0 || j == 0)
                    dp[i][j] = 1; // base case: border cells
                else
                    dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1],
                                             dp[i - 1][j - 1]});
                bestSide = std::max(bestSide, dp[i][j]);
            }
        }

        return bestSide * bestSide;
    }
};
