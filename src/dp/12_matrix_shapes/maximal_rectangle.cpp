/**
 * @file maximal_rectangle.cpp
 * @brief LeetCode 85: Maximal Rectangle.
 *
 * Problem: Maximal Rectangle
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/maximal-rectangle/
 *
 * Given a rows x cols binary matrix filled with 0's and 1's, find the largest rectangle containing only 1's and return its area.
 *
 *  
 *
 * Example 1:
 *
 * Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
 * Output: 6
 * Explanation: The maximal rectangle is shown in the above picture.
 *
 * Example 2:
 *
 * Input: matrix = [["0"]]
 * Output: 0
 *
 * Example 3:
 *
 * Input: matrix = [["1"]]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - rows == matrix.length
 *
 * - cols == matrix[i].length
 *
 * - 1 <= rows, cols <= 200
 *
 * - matrix[i][j] is '0' or '1'.
 */

#include <string>
#include <vector>
#include <algorithm>
#include <stack>

/**
 * Reduction to histograms: fix the bottom edge of the rectangle on
 * row i. Each column j then contributes a bar whose height is the run
 * of consecutive '1's ending at (i, j), and the best rectangle with
 * bottom edge on row i is the largest rectangle inside that histogram.
 * Trying every row as the bottom edge covers every all-'1' rectangle.
 *
 * State:     dp[i,j] = number of consecutive '1's in column j ending
 *            at row i (1-based) - the histogram bar height of column j
 *            when row i is the bottom edge.
 * Recurrence: dp[i,j] = dp[i-1,j] + 1 if matrix[i,j] == '1', else 0
 *            - a '1' extends the run above it, a '0' breaks it.
 *            Per row, a monotonic increasing stack finds each bar's
 *            widest span where it is the minimum height: when a shorter
 *            bar arrives, taller bars are popped and their rectangle
 *            (height x span) is finalized; a sentinel height 0 at the
 *            end flushes the stack.
 * Base case: dp[0,j] = 0 for all j (virtual row above the matrix).
 * Answer:    max over all rows of the largest histogram rectangle.
 *
 * Example: matrix = 1 0 1 0 0
 *                   1 0 1 1 1
 *                   1 1 1 1 1
 *                   1 0 0 1 0
 *          row heights: [1,0,1,0,0] -> best 1
 *                       [2,0,2,1,1] -> best 3
 *                       [3,1,3,2,2] -> best 6
 *                       [4,0,0,3,0] -> best 4
 *          answer 6.
 */
class Solution
{
public:
    int maximalRectangle(std::vector<std::vector<char>> &matrix)
    {
        size_t cols = matrix[0].size();
        std::vector<int> heights(cols, 0); // dp of the current row
        int best = 0;

        for (const auto &row : matrix)
        {
            for (size_t j = 0; j < cols; ++j)
                heights[j] = (row[j] == '1') ? heights[j] + 1 : 0;
            best = std::max(best, largestRectangleArea(heights));
        }

        return best;
    }

private:
    // Largest rectangle in a histogram, monotonic increasing stack.
    int largestRectangleArea(const std::vector<int> &heights)
    {
        size_t n = heights.size();
        std::stack<size_t> st; // indices with increasing heights
        int best = 0;

        for (size_t i = 0; i <= n; ++i)
        {
            int cur = (i == n) ? 0 : heights[i]; // sentinel flushes stack
            while (!st.empty() && heights[st.top()] > cur)
            {
                int height = heights[st.top()];
                st.pop();
                size_t left = st.empty() ? 0 : st.top() + 1;
                int width = static_cast<int>(i - left);
                best = std::max(best, height * width);
            }
            st.push(i);
        }

        return best;
    }
};
