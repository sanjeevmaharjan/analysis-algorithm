/**
 * @file longest_increasing_path_in_a_matrix.cpp
 * @brief LeetCode 329: Longest Increasing Path in a Matrix.
 *
 * Problem: Longest Increasing Path in a Matrix
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/longest-increasing-path-in-a-matrix/
 *
 * Given an m x n integers matrix, return the length of the longest increasing path in matrix.
 *
 * From each cell, you can either move in four directions: left, right, up, or down. You may not move diagonally or move outside the boundary (i.e., wrap-around is not allowed).
 *
 *  
 *
 * Example 1:
 *
 * Input: matrix = [[9,9,4],[6,6,8],[2,1,1]]
 * Output: 4
 * Explanation: The longest increasing path is [1, 2, 6, 9].
 *
 * Example 2:
 *
 * Input: matrix = [[3,4,5],[3,2,6],[2,2,1]]
 * Output: 4
 * Explanation: The longest increasing path is [3, 4, 5, 6]. Moving diagonally is not allowed.
 *
 * Example 3:
 *
 * Input: matrix = [[1]]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - m == matrix.length
 *
 * - n == matrix[i].length
 *
 * - 1 <= m, n <= 200
 *
 * - 0 <= matrix[i][j] <= 231 - 1
 */

#include <string>
#include <vector>
#include <algorithm>
#include <utility>

/**
 * State:     dp[i,j] = length of the longest strictly increasing
 *            path that STARTS at cell (i,j) (1-based, i = 1..m
 *            rows, j = 1..n columns).
 * Recurrence: dp[i,j] = 1 + max{ dp[ni,nj] : (ni,nj) a 4-direction
 *            neighbour with matrix[ni,nj] > matrix[i,j] }
 *            - step to a greater neighbour and follow its best
 *            path. Every step strictly increases the value, so no
 *            cycles are possible and the subproblems form a DAG.
 * Base case: dp[i,j] = 1 when no neighbour is greater - the path
 *            is just the cell itself.
 * Answer:    max over all dp[i,j] - the path can start anywhere.
 *
 * Computation order: a cell only depends on GREATER neighbours, so
 * processing cells in decreasing value order guarantees every
 * neighbour read is already final. (This is the iterative form of
 * DFS + memoization, without recursion depth up to m*n.)
 *
 * Example: matrix = [[9,9,4],[6,6,8],[2,1,1]]
 *          dp = [[1,1,2],
 *                [2,2,1],
 *                [3,4,2]]  ->  answer 4
 *          (path 1 -> 2 -> 6 -> 9 starting at row 3, column 2)
 */
class Solution
{
public:
    int longestIncreasingPath(std::vector<std::vector<int>> &matrix)
    {
        int m = matrix.size();
        int n = matrix[0].size();

        // all cells, largest value first
        std::vector<std::pair<int, int>> cells;
        cells.reserve(m * n);
        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                cells.push_back({i, j});
            }
        }
        std::sort(cells.begin(), cells.end(),
                  [&](const std::pair<int, int> &a, const std::pair<int, int> &b)
                  {
                      return matrix[a.first][a.second] > matrix[b.first][b.second];
                  });

        std::vector<std::vector<int>> dp(m, std::vector<int>(n, 1));
        const int di[4] = {-1, 1, 0, 0};
        const int dj[4] = {0, 0, -1, 1};

        int answer = 1;
        for (auto [i, j] : cells)
        {
            for (int dir = 0; dir < 4; ++dir)
            {
                int ni = i + di[dir];
                int nj = j + dj[dir];
                if (ni < 0 || ni >= m || nj < 0 || nj >= n)
                {
                    continue;
                }
                if (matrix[ni][nj] > matrix[i][j])
                {
                    // greater neighbour: already computed
                    dp[i][j] = std::max(dp[i][j], dp[ni][nj] + 1);
                }
            }
            answer = std::max(answer, dp[i][j]);
        }

        return answer;
    }
};
