/**
 * @file count_square_submatrices_with_all_ones.cpp
 * @brief LeetCode 1277: Count Square Submatrices with All Ones.
 *
 * Problem: Count Square Submatrices with All Ones
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/count-square-submatrices-with-all-ones/
 *
 * Given a m * n matrix of ones and zeros, return how many square submatrices have all ones.
 *
 *  
 *
 * Example 1:
 *
 * Input: matrix =
 * [
 *   [0,1,1,1],
 *   [1,1,1,1],
 *   [0,1,1,1]
 * ]
 * Output: 15
 * Explanation:
 * There are 10 squares of side 1.
 * There are 4 squares of side 2.
 * There is 1 square of side 3.
 * Total number of squares = 10 + 4 + 1 = 15.
 *
 * Example 2:
 *
 * Input: matrix =
 * [
 * [1,0,1],
 * [1,1,0],
 * [1,1,0]
 * ]
 * Output: 7
 * Explanation:
 * There are 6 squares of side 1.
 * There is 1 square of side 2.
 * Total number of squares = 6 + 1 = 7.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= arr.length <= 300
 *
 * - 1 <= arr[0].length <= 300
 *
 * - 0 <= arr[i][j] <= 1
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = side length of the largest all-ones square whose
 *            bottom-right corner is cell (i, j) (1-based). This is also
 *            the number of all-ones squares ending at (i, j), one for
 *            each side length 1, 2, ..., dp[i,j].
 * Recurrence: if matrix[i,j] == 0, dp[i,j] = 0 - no square ends here.
 *            If matrix[i,j] == 1:
 *            dp[i,j] = 1 + min(dp[i-1,j], dp[i,j-1], dp[i-1,j-1])
 *            - a square ending here extends the squares ending above,
 *            left, and diagonally; the smallest of the three is the
 *            bottleneck, because all three must be all-ones for the
 *            bigger square to be all-ones.
 * Base case: first row and column: dp[i,j] = 1 if the cell is 1,
 *            else 0 (only 1x1 squares fit against the border).
 * Answer:    sum of dp[i,j] over all cells - every square submatrix
 *            has a unique bottom-right corner, so counting squares by
 *            their corner counts each exactly once.
 *
 * Example: matrix = 0 1 1 1        dp = 0 1 1 1
 *                   1 1 1 1             1 1 2 2
 *                   0 1 1 1             0 1 2 3
 *          sum of dp = 15  ->  answer 15
 *          (10 of side 1, 4 of side 2, 1 of side 3).
 */
class Solution
{
public:
    int countSquares(std::vector<std::vector<int>> &matrix)
    {
        size_t rows = matrix.size();
        size_t cols = matrix[0].size();
        std::vector<std::vector<int>> dp(rows, std::vector<int>(cols, 0));
        int answer = 0;

        for (size_t i = 0; i < rows; ++i)
        {
            for (size_t j = 0; j < cols; ++j)
            {
                if (matrix[i][j] != 1)
                    continue; // dp[i,j] stays 0
                if (i == 0 || j == 0)
                    dp[i][j] = 1; // base case: border cells
                else
                    dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1],
                                             dp[i - 1][j - 1]});
                answer += dp[i][j]; // squares ending at (i, j)
            }
        }

        return answer;
    }
};
