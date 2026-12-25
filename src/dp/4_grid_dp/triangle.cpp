/**
 * @file triangle.cpp
 * @brief LeetCode 120: Triangle.
 *
 * Problem: Triangle
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/triangle/
 *
 * Given a triangle array, return the minimum path sum from top to bottom.
 *
 * For each step, you may move to an adjacent number of the row below. More formally, if you are on index i on the current row, you may move to either index i or index i + 1 on the next row.
 *
 *  
 *
 * Example 1:
 *
 * Input: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
 * Output: 11
 * Explanation: The triangle looks like:
 * 2
 * 3 4
 * 6 5 7
 * 4 1 8 3
 * The minimum path sum from top to bottom is 2 + 3 + 5 + 1 = 11 (underlined above).
 *
 * Example 2:
 *
 * Input: triangle = [[-10]]
 * Output: -10
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= triangle.length <= 200
 *
 * - triangle[0].length == 1
 *
 * - triangle[i].length == triangle[i - 1].length + 1
 *
 * - -104 <= triangle[i][j] <= 104
 *
 *  
 *
 * Follow up: Could you do this using only O(n) extra space, where n is the total number of rows in the triangle?
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum path sum from cell (i,j) down to the
 *            bottom row, including both ends (1-based, i = 1..n rows,
 *            j = 1..i columns in row i).
 * Recurrence: dp[i,j] = triangle[i,j] + min(dp[i+1,j], dp[i+1,j+1])
 *            - from (i,j) the next step goes to the cell directly
 *            below-left (i+1,j) or below-right (i+1,j+1), whichever
 *            continuation is cheaper. Working bottom-up means both
 *            are already known, and no edge cases appear.
 * Base case: dp[n,j] = triangle[n,j] on the bottom row - the path
 *            is just that cell.
 * Answer:    dp[1,1] - cheapest path starting at the top.
 *
 * Example: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
 *          dp = [[11],
 *                [9,10],
 *                [7,6,10],
 *                [4,1,8,3]]  ->  answer 11
 */
class Solution
{
public:
    int minimumTotal(std::vector<std::vector<int>> &triangle)
    {
        int n = triangle.size();

        // dp has the same shape as the triangle
        std::vector<std::vector<int>> dp = triangle;

        // bottom row is already the base case; fold each row above it
        for (int i = n - 2; i >= 0; --i)
        {
            for (int j = 0; j <= i; ++j)
            {
                dp[i][j] = triangle[i][j] + std::min(dp[i + 1][j], dp[i + 1][j + 1]);
            }
        }

        return dp[0][0];
    }

    /**
     * One row only (the follow-up's O(n) space): dp[j] holds the
     * folded value for column j of the row below. Folding row i into
     * it left to right is safe because dp[j] and dp[j+1] are both
     * still row-below values when column j is computed - dp[j+1]
     * is only overwritten in the next iteration.
     */
    int minimumTotalOptimization(std::vector<std::vector<int>> &triangle)
    {
        int n = triangle.size();

        std::vector<int> dp = triangle[n - 1]; // base case: bottom row

        for (int i = n - 2; i >= 0; --i)
        {
            for (int j = 0; j <= i; ++j)
            {
                dp[j] = triangle[i][j] + std::min(dp[j], dp[j + 1]);
            }
        }

        return dp[0];
    }
};
